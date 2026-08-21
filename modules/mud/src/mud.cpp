#include "mud.h"

#include <iostream>

#include "logger.h"
#include "console.h"

MUD* MUD::m_Instance = nullptr;

MUD::MUD():
    m_Shutdown(false)
{

}

MUD::~MUD()
{

}

MUD* MUD::getInstance()
{
    if (!m_Instance)
    {
        m_Instance = new MUD();
    }
    return m_Instance;
}

bool MUD::start()
{
    LOG_INFO("Starting MUD.");
    m_Server.start();
    Console::getInstance(); // init singleton
    return true;
}

bool MUD::shutdown()
{
    if (!m_Shutdown)
    {
        m_Shutdown = true;
        // do shutdown stuff
        return true;
    }
    return false;
}

bool MUD::parseConsoleCommand(std::string cmd)
{
    Console::getInstance()->parseCommand(cmd);
    return false;
}

std::vector<Client*> MUD::getClients()
{
    return m_Server.getClients();
}
