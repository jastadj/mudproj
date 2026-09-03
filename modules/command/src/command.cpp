#include "command.h"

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
    int word_count = 0;
    for (auto& word : words)
    {
        std::stringstream oss;
        oss << word_count << "=" << word << "\n";
        client->send(oss.str());
    }
}
