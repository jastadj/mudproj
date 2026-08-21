#ifndef MUD_WELCOME_H
#define MUD_WELCOME_H

#include <string>

class Client;

namespace Welcome
{
    bool doClientOutput(Client* client);
    bool doClientInput(Client* client, std::string s);
}

#endif