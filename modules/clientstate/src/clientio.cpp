#include "clientio.h"

#include "client.h"
#include "welcome.h"

bool ClientIO::doClientOutput(Client* client)
{
    if (client)
    {
        CLIENTSTATE state = client->getState();
        if (state > CLIENTSTATE::CS_WELCOME_FIRST && state < CLIENTSTATE::CS_WELCOME_LAST)
        {
            return Welcome::doClientOutput(client);
        }
        return true;
    }
    return false;
}

bool ClientIO::doClientInput(Client* client, std::string cmd)
{
    if (client)
    {
        CLIENTSTATE state = client->getState();
        if (state > CLIENTSTATE::CS_WELCOME_FIRST && state < CLIENTSTATE::CS_WELCOME_LAST)
        {
            return Welcome::doClientInput(client, cmd);
        }
        return true;
    }
    return false;
}
