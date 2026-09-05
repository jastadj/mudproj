#include "mainstate.h"

#include <sstream>

#include "client.h"
#include "user.h"
#include "tools.h"
#include "logger.h"
#include "commandparser.h"

using namespace Main;

bool Main::doClientOutput(Client* client)
{
    if (client)
    {
        switch (client->getState())
        {
        case CS_MAIN_PROMPT:
            client->send(">\n");
            break;
        default:
            return false;
        }
        return true;
    }
    return false;
}

bool Main::doClientInput(Client* client, std::string s)
{
    if (client)
    {
        switch (client->getState())
        {
        case CLIENTSTATE::CS_MAIN_PROMPT:
            CommandParser::parse(client, s);
            break;
        default:
            return false;
        }
        return true;
    }
    return false;
}
