#include "welcome.h"

#include <sstream>

#include "client.h"
#include "user.h"
#include "tools.h"
#include "logger.h"
#include "mud.h"

bool Welcome::doClientOutput(Client* client)
{
    if (client)
    {
        switch (client->getState())
        {
        case CS_WELCOME_BANNER:
            client->send("WELCOME!\n");
            client->setState(CS_WELCOME_LOGIN);
            doClientOutput(client);
            break;
        case CS_WELCOME_LOGIN:
            client->send("Enter login:\n");
            break;
        case CLIENTSTATE::CS_WELCOME_LOGIN_PASSWORD:
            client->send("Enter password: \n");
            break;
        case CS_WELCOME_NEW_USER:
            client->send("Create new user? y/n");
            break;
        case CS_WELCOME_NEW_USER_PASSWORD:
            client->send("Enter new password: ");
            break;
        case CS_WELCOME_NEW_USER_PASSWORD_CONFIRM:
            client->send("Confirm password: ");
            break;
        default:
            return false;
        }
        return true;
    }
    return false;
}

bool Welcome::doClientInput(Client* client, std::string s)
{
    if (client)
    {
        switch (client->getState())
        {
        case CS_WELCOME_LOGIN:
        {
            if (!s.empty())
            {
                // Check if user exists
                if (User::exists(s))
                {
                    client->setState(CLIENTSTATE::CS_WELCOME_LOGIN_PASSWORD);
                }
                // User doesn't exist, create new user?
                else
                {
                    // New username valid?
                    if (User::validUsername(s))
                    {
                        std::stringstream oss;
                        oss << "User '" << s << "' does not exist.\n";
                        client->send(oss.str());
                        client->setState(CLIENTSTATE::CS_WELCOME_NEW_USER);
                    }
                    else
                    {
                        client->send("Invalid username.");
                        client->setState(CLIENTSTATE::CS_WELCOME_LOGIN);
                    }
                }
            }
        }
            break;
        case CLIENTSTATE::CS_WELCOME_LOGIN_PASSWORD:
        {
            bool result = false;
            if (client->m_Data.command_history.size() >= 1)
            {
                std::string username = client->m_Data.command_history[client->m_Data.command_history.size() - 1];
                const User* newuser = User::getUser(username);
                if (newuser && newuser->validCredential(s))
                {
                    client->m_User = newuser;
                    result = true;
                    LOG_INFO(newuser->getUsername() << " has logged in.");
                    client->send("Logged in as " + newuser->getUsername() + ".\n");
                }
            }
            if (result)
            {
                client->setState(CLIENTSTATE::CS_MAIN_PROMPT);
            }
            else
            {
                client->send("Invalid password.\n");
                client->setState(CLIENTSTATE::CS_WELCOME_LOGIN);
            }
        }
            break;
        case CLIENTSTATE::CS_WELCOME_NEW_USER:
            if (Tools::isYes(s))
            {
                client->setState(CLIENTSTATE::CS_WELCOME_NEW_USER_PASSWORD);
            }
            else
            {
                client->setState(CLIENTSTATE::CS_WELCOME_LOGIN);
            }
            break;
        case CLIENTSTATE::CS_WELCOME_NEW_USER_PASSWORD:
            if (User::validPassword(s))
            {
                client->setState(CLIENTSTATE::CS_WELCOME_NEW_USER_PASSWORD_CONFIRM);
            }
            else
            {
                client->send("Invalid password format.\n");
                client->setState(CLIENTSTATE::CS_WELCOME_LOGIN);
            }
            break;
        case CLIENTSTATE::CS_WELCOME_NEW_USER_PASSWORD_CONFIRM:
            {
                bool result = false;
                if (client->m_Data.command_history.size() >= 3)
                {
                    // If password confirmed, create new user
                    if (client->m_Data.command_history[client->m_Data.command_history.size() - 1] == s)
                    {
                        std::string uname = client->m_Data.command_history[client->m_Data.command_history.size() - 3];
                        result = MUD::createNewUser(uname, s);
                        if (result)
                        {
                            const User* newuser = User::getUser(uname);
                            if (newuser)
                            {
                                client->m_User = newuser;
                                result = true;
                            }
                        }
                    }
                    else
                    {
                        client->send("Passwords do not match!\n");
                        client->setState(CLIENTSTATE::CS_WELCOME_LOGIN);
                    }
                }

                if (!result)
                {
                    client->send("Error creating new user.\n");
                    client->setState(CLIENTSTATE::CS_WELCOME_LOGIN);
                }
                else
                {
                    client->send("Created new user '" + client->m_User->getUsername() + "'\n");
                    client->setState(CLIENTSTATE::CS_MAIN_PROMPT);
                }
            }
            break;
        default:
            return false;
        }
        return true;
    }
    return false;
}