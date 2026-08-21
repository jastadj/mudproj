#ifndef MUD_CLIENT_H
#define MUD_CLIENT_H

#include <thread>

#include <sockpp/tcp_socket.h>

class Client
{
public:
    Client(sockpp::tcp_socket* sock);
    ~Client();

    bool isOpen();
    bool close();

    int getPort();
    int getHandle();

    void parseCommand(std::string cmd);

private:
    bool m_Shutdown;
    sockpp::tcp_socket* m_Socket;

    std::thread* m_ListenThread;
    void listenLoop();
};

#endif