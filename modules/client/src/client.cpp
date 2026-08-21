#include "client.h"

#include <sstream>

#include "logger.h"

Client::Client(sockpp::tcp_socket* sock):
    m_Shutdown(false)
    , m_Socket(sock)
    , m_ListenThread(nullptr)
{
    if (m_Socket)
    {
        LOG_INFO("Client constructed, socket handle " << sock->handle());
        m_ListenThread = new std::thread(&Client::listenLoop, this);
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
    if (m_Socket)
    {
        m_Socket->close();
        return true;
    }
    return false;
}

int Client::getPort()
{
    if (m_Socket)
    {
        return m_Socket->peer_address().port();
    }
    return 0;
}

int Client::getHandle()
{
    if (m_Socket)
    {
        return m_Socket->handle();
    }
    return 0;
}

void Client::parseCommand(std::string cmd)
{
    if (m_Socket)
    {
        std::stringstream oss;
        oss << "> " << cmd;
        m_Socket->write_n(oss.str().c_str(), oss.str().size());
    }
}

void Client::listenLoop()
{
    if (m_Socket)
    {
        ssize_t n;
        char buf[512];

        while ( ((n = m_Socket->read(buf, sizeof(buf))) > 0) && !m_Shutdown)
        {
            parseCommand(buf);
            memset(buf, '\0', sizeof(buf));
        }
        std::cout << "Connection closed from " << m_Socket->peer_address() << std::endl;
    }
}