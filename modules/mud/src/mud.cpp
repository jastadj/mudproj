#include "mud.h"

#include <iostream>

#include "logger.h"
#include "console.h"
#include "client.h"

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
    if (!getInstance()->m_Server.start())
    {
        LOG_ERROR("Error starting server.");
        return false;
    }
    Console::getInstance(); // init singleton
    m_Instance->m_Initialized = true;
    return true;
}

bool MUD::shutdown()
{
    if (!getInstance()->m_Shutdown)
    {
        m_Instance->m_Shutdown = true;
        m_Instance->m_Server.shutdown();
        return true;
    }
    return false;
}

bool MUD::isInitialized()
{
    if (m_Instance)
    {
        return m_Instance->m_Initialized;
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
    return getInstance()->m_Server.getClients();
}

bool MUD::closeClient(int handle)
{
    return getInstance()->m_Server.closeClient(handle);
}

void MUD::closeAllClients()
{
    getInstance()->m_Server.closeAllClients();
}