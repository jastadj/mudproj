#include "commandparser.h"

#include <sstream>

#include "client.h"
#include "tools.h"

void CommandParser::parse(Client* client, std::string s)
{
    if (!client || s.empty())
    {
        return;
    }

    std::vector<std::string> words = Tools::split(s);
    Command* cmd = getCommand(client, words);
    
    if (!cmd)
    {
        client->send("Huh?\n");
    }
    else
    {
        
    }
}

Command* CommandParser::getCommand(Client* client, std::vector<std::string>& words)
{
    Command* command = nullptr;
    if (client && !words.empty())
    {
        std::string cmd = words[0];
        words.erase(words.begin());

        
    }
    return command;
}