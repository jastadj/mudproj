#ifndef MUD_CLIENTDATA_H
#define MUD_CLIENTDATA_H

#include <vector>
#include <string>

#define MAX_COMMAND_HISTORY 20

struct ClientData
{
    std::vector<std::string> command_history;
};

#endif