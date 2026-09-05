#ifndef MUD_COMMCOMMANDS_H
#define MUD_COMMCOMMANDS_H

#include <vector>

class Command;

class CommCommands
{
    CommCommands() = delete;

    static std::vector<Command*> m_Commands;
};

#endif