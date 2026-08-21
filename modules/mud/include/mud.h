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
    bool start();
    bool shutdown();

    bool parseConsoleCommand(std::string cmd);

    std::vector<Client*> getClients();

private:
    MUD();
    ~MUD();
    static MUD* m_Instance;
    bool m_Shutdown;
    
    Server m_Server;

};

#endif