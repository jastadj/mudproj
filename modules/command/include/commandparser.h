#ifndef MUD_COMMANDPARSER_H
#define MUD_COMMANDPARSER_H

#include <string>
#include <vector>
#include <functional>

class Client;

struct Command
{
    std::function<void(std::vector<std::string>())> fnc;
};

class CommandParser
{
public:
    CommandParser() = delete;

    static void parse(Client* client, std::string s);
    static Command* getCommand(Client* client, std::vector<std::string>& words);

};

#endif