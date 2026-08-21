#include "welcome.h"

#include <sstream>

#include "client.h"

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
            std::stringstream oss;
            oss << "Uknown user '" << s << "'" << "\n";
            client->send(oss.str());
        }
            break;
        default:
            return false;
        }
        return true;
    }
    return false;
}