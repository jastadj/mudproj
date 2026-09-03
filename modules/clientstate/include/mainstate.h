#ifndef MUD_MAIN_H
#define MUD_MAIN_H

#include <string>

class Client;

namespace Main
{
    bool doClientOutput(Client* client);
    bool doClientInput(Client* client, std::string s);
}

#endif