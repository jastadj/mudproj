#ifndef MUD_CLIENTIO_H
#define MUD_CLIENTIO_H

#include <string>

class Client;

namespace ClientIO
{
    bool doClientOutput(Client* client);
    bool doClientInput(Client* client, std::string cmd);
};

#endif