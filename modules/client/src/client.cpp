#include "client.h"

#include <sstream>

#include "logger.h"
#include "tools.h"
#include "server.h"
#include "mud.h"
#include "clientio.h"

Client::Client(sockpp::tcp_socket* sock, Server* server):
    m_User(nullptr)
    , m_Shutdown(false)
    , m_Socket(sock)
    , m_Server(server)
    , m_ListenThread(nullptr)
    , m_LastCommandTime(std::chrono::system_clock::now())
    , m_CommandProcessorReady(false)
    , m_CommandProcessorThread(nullptr)
{
    if (m_Socket)
    {
        LOG_INFO("Client constructed, socket handle " << sock->handle());
        m_State = CLIENTSTATE::CS_WELCOME_BANNER;
        ClientIO::doClientOutput(this);
        m_ListenThread = new std::thread(&Client::listenLoop, this);
        m_CommandProcessorThread = new std::thread(&Client::commandProcessor, this);
    }
    else
    {
        LOG_ERROR("Error constructing Client, socket is null!");
    }
}

Client::~Client()
{
    close();
}

bool Client::isOpen()
{
    if (m_Socket)
    {
        return m_Socket->is_open();
    }
    return false;
}

bool Client::close()
{
    m_Shutdown = true;
   
    // Shutdown command processor
    m_CommandProcessorCV.notify_all();
    m_CommandProcessorThread->join();
    delete m_CommandProcessorThread;
    m_CommandProcessorThread = nullptr;

    // Close socket
    if (m_Socket)
    {
        int handle = m_Socket->handle();
        m_Socket->close();
        m_ListenThread->join();
        delete m_ListenThread;
        m_ListenThread = nullptr;
        LOG_INFO("Closed client " << handle);
    }
    return true;
}

int Client::getIdleSeconds()
{
    return (int)(std::chrono::system_clock::now() - m_LastCommandTime).count() * 1e-7;
}

int Client::getID()
{
    if (m_Socket)
    {
        return m_Socket->handle();
    }
    return 0;
}

void Client::addCommand(const std::string& cmd)
{
    m_CommandsMutex.lock();
    m_Commands.emplace_back(cmd);
    m_LastCommandTime = std::chrono::system_clock::now();
    m_CommandsMutex.unlock();
}

void Client::send(std::string s)
{
    if (m_Socket)
    {
        m_Socket->write_n(s.c_str(), s.size());
    }
}

CLIENTSTATE Client::getState()
{
    CLIENTSTATE state;
    m_StateMutex.lock();
    state = m_State;
    m_StateMutex.unlock();
    return state;
}

bool Client::setState(CLIENTSTATE state)
{
    m_StateMutex.lock();
    m_State = state;
    m_StateMutex.unlock();
    return true;
}

void Client::listenLoop()
{
    if (m_Socket)
    {
        ssize_t n;
        char buf[512];

        while ( ((n = m_Socket->read(buf, sizeof(buf))) > 0) && !m_Shutdown)
        {
            std::string bufstr = Tools::simplifyString(buf);
            addCommand(bufstr);

            m_CommandProcessorReady = true;
            m_CommandProcessorCV.notify_all();

            memset(buf, '\0', sizeof(buf));
        }
        std::cout << "Connection closed from " << m_Socket->peer_address() << std::endl;
        if (m_Socket->is_open())
        {
            bool result = m_Socket->close();
        }
    }
}

void Client::commandProcessor()
{
    std::unique_lock<std::mutex> lock(m_CommandProcessorMutex);

    while (!m_Shutdown)
    {
        m_CommandProcessorCV.wait(lock, [&] { return m_CommandProcessorReady || m_Shutdown; });
        
        if (m_Shutdown)
        {
            break;
        }

        // FIFO pop a command from the queue
        std::string cmd;
        m_CommandsMutex.lock();
        if (!m_Commands.empty())
        {
            cmd = m_Commands[0];
            m_Commands.erase(m_Commands.begin());
        }
        m_CommandsMutex.unlock();

        // Process the command
        ClientIO::doClientInput(this, cmd);
        // Capture last command
        m_Data.command_history.push_back(cmd);
        while (m_Data.command_history.size() > MAX_COMMAND_HISTORY)
        {
            m_Data.command_history.erase(m_Data.command_history.begin());
        }
        // Print State Output
        ClientIO::doClientOutput(this);
        // Done
        m_CommandProcessorReady = false;
    }
}
