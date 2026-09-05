#include "mud.h"

#include <iostream>

#include "logger.h"
#include "console.h"
#include "client.h"
#include "serializer.h"
#include "tools.h"
#include "user.h"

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

    // Load Data
    const std::string mudfile("mud.json");
    if (Serializer::load(mudfile))
    {
        LOG_INFO("Loaded data from '" << mudfile << "'.");
    }

    // Start Server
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

std::size_t MUD::getUptime_s()
{
    if (m_Instance)
    {
        return m_Instance->m_Server.getUptime_s();
    }
    return 0;
}

bool MUD::parseConsoleCommand(std::string cmd)
{
    Console::getInstance()->parse(cmd);
    return false;
}

bool MUD::save(std::string filename)
{
    return Serializer::save(filename);
}

int MUD::getUserCount()
{
    return User::getUserCount();
}

const User* MUD::createNewUser(std::string username, std::string password)
{
    const User* user = nullptr;
    username = Tools::toLower(username);
    user = User::addUser(username, password);
    if (user)
    {
        User* edit_user = const_cast<User*>(user);
        if (edit_user)
        {
            LOG_INFO("Created new user '" << username << "'");
            std::chrono::system_clock::time_point created_on = std::chrono::system_clock::now();
            edit_user->m_CreationEpoch_s = std::chrono::duration_cast<std::chrono::seconds>(created_on.time_since_epoch()).count();
        }
        else
        {
            user = nullptr;
        }
    }
    return user;
}

int MUD::getClientCount()
{
    if (m_Instance)
    {
        return m_Instance->m_Server.getClientCount();
    }
    return 0;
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