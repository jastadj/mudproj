#include "user.h"

#include "logger.h"
#include "tools.h"

// Statics
std::mutex User::m_UsersMutex = std::mutex();
std::vector<User> User::m_Users = std::vector<User>();

User::User(std::string username, std::string password):
    m_Username(username)
    , m_Password(password)
    , m_CreationEpoch_s(0)
{

}

bool User::exists(std::string username)
{
    bool result = false;
    username = Tools::toLower(username);

    m_UsersMutex.lock();
    for (auto& user : m_Users)
    {
        if (Tools::toLower(user.m_Username) == username)
        {
            result = true;
            break;
        }
    }
    m_UsersMutex.unlock();
    return result;
}

const User* User::addUser(std::string username, std::string password)
{
    User* user = nullptr;
    username = Tools::toLower(username);
    if (!exists(username) && validUsername(username) && validPassword(password))
    {
        m_UsersMutex.lock();
        m_Users.emplace_back(User(username, password));
        user = &m_Users.back();
        m_UsersMutex.unlock();
        LOG_INFO("Added user '" << username << "'.");
    }
    return user;
}

int User::getUserCount()
{
    int count = 0;
    m_UsersMutex.lock();
    count = (int)m_Users.size();
    m_UsersMutex.unlock();
    return count;
}

const User* User::getUser(std::string username)
{
    User* userptr = nullptr;
    m_UsersMutex.lock();
    for (auto& user : m_Users)
    {
        if (user.m_Username == username)
        {
            userptr = &user;
            break;
        }
    }
    m_UsersMutex.unlock();
    return userptr;
}

const User* User::getUser(std::size_t index)
{
    User* userptr = nullptr;
    m_UsersMutex.lock();
    if (index < m_Users.size())
    {
        userptr = &m_Users[index];
    }
    m_UsersMutex.unlock();
    return userptr;
}

bool User::validUsername(std::string username)
{
    if (username.empty())
    {
        return false;
    }
    return true;
}

bool User::validPassword(std::string password)
{
    if (password.empty())
    {
        return false;
    }
    return true;
}

std::string User::getUsername() const
{
    return m_Username;
}

bool User::validCredential(std::string password) const
{
    return (password == m_Password);
}

unsigned long long User::getCreationEpoch_s() const
{
    return m_CreationEpoch_s;
}