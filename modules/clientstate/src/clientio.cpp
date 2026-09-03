#include "clientio.h"

#include "client.h"
#include "welcome.h"
#include "mainstate.h"

bool ClientIO::doClientOutput(Client* client)
{
    if (client)
    {
        CLIENTSTATE state = client->getState();
        if (state > CLIENTSTATE::CS_WELCOME_FIRST && state < CLIENTSTATE::CS_WELCOME_LAST)
        {
            return Welcome::doClientOutput(client);
        }
        else if (state > CLIENTSTATE::CS_MAIN_FIRST && state < CLIENTSTATE::CS_MAIN_LAST)
        {
            return Main::doClientOutput(client);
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
        else if (state > CLIENTSTATE::CS_MAIN_FIRST && state < CLIENTSTATE::CS_MAIN_LAST)
        {
            return Main::doClientInput(client, cmd);
        }
        return true;
    }
    return false;
}
