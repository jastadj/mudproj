#ifndef MUD_CLIENT_H
#define MUD_CLIENT_H

#include <thread>
#include <mutex>
#include <chrono>
#include <condition_variable>

#include <sockpp/tcp_socket.h>

#include "clientstate.h"
#include "clientdata.h"
#include "user.h"

class Server;
class User;

class Client
{
public:
    Client(sockpp::tcp_socket* sock, Server* server);
    ~Client();

    int getID();

    ClientData m_Data;
    const User* m_User;

    bool isOpen();
    bool close();

    int getIdleSeconds();

    void addCommand(const std::string& cmd);

    void send(std::string s);

    CLIENTSTATE getState();
    bool setState(CLIENTSTATE state);

private:
    bool m_Shutdown;
    sockpp::tcp_socket* m_Socket;

    std::mutex m_StateMutex;
    CLIENTSTATE m_State;

    // Server Callback
    Server* m_Server;

    // Listen for command input
    std::thread* m_ListenThread;
    void listenLoop();

    // Command Processor
    std::mutex m_CommandsMutex;
    std::mutex m_CommandProcessorMutex;
    std::vector<std::string> m_Commands;
    std::chrono::system_clock::time_point m_LastCommandTime;
    std::condition_variable m_CommandProcessorCV;
    bool m_CommandProcessorReady;
    std::thread* m_CommandProcessorThread;
    void commandProcessor();
};

#endif