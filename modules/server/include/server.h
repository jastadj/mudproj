#ifndef MUD_SERVER_H
#define MUD_SERVER_H

#include <cstdlib>
#include <string>
#include <thread>
#include <vector>
#include <mutex>
#include <chrono>

#include <sockpp/tcp_acceptor.h>

class Client;

class Server
{
public:
    Server();
    ~Server();
    bool start();
    bool shutdown();
    static std::string getSockppVersion();
    std::size_t getUptime_s();

    int getClientCount();
    std::vector<Client*> getClients();
    bool closeClient(int handle);
    void closeAllClients();
    void updateClients();

private:
    bool m_Shutdown;
    int m_Port;
    sockpp::tcp_acceptor* m_TCPAcceptor;
    std::chrono::system_clock::time_point m_StartTime;

    // Listen for incoming connections
    std::thread* m_ListenThread;
    void listenLoop();

    // Clients
    Client* createClient(sockpp::tcp_socket* sock);
    std::mutex m_ClientsMutex;
    std::vector<Client*> m_Clients;
    
};

#endif