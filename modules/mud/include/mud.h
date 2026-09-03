#ifndef MUD_H
#define MUD_H

#include <thread>
#include <vector>

#include "server.h"

class Client;

class MUD
{
public:
    static MUD* getInstance();
    static bool start();
    static bool shutdown();
    static bool isInitialized();
    static std::size_t getUptime_s();

    static bool parseConsoleCommand(std::string cmd);

    // Data
    static bool save(std::string filename);

    // Users
    static int getUserCount();


    // Clients
    static int getClientCount();
    static std::vector<Client*> getClients();
    static bool closeClient(int handle);
    static void closeAllClients();

private:
    MUD();
    ~MUD();
    static MUD* m_Instance;
    bool m_Initialized;
    bool m_Shutdown;
    
    Server m_Server;
};

#endif