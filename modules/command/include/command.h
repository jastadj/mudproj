#ifndef MUD_COMMAND_H
#define MUD_COMMAND_H

#include <string>

class Client;

struct Command
{
    std::string description;
};

class CommandParser
{
public:
    CommandParser() = delete;

    static void parse(Client* client, std::string s);

};

#endif