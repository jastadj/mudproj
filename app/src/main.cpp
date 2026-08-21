#include <cstdlib>
#include <iostream>

#include "mud.h"
#include "logger.h"

int main(int argc, char* argv[])
{
    // Init the logger   
    if (!Logger::init())
    {
        return 1;
    }

    if (!MUD::start())
    {
        LOG_ERROR("Unable to start MUD.");
        return 2;
    }

    bool quit = false;
    while (!quit)
    {
        std::string buf;
        std::cout << "> ";
        std::getline(std::cin, buf);

        if (buf.empty())
        {
            continue;
        }

        if (buf == "quit")
        {
            quit = true;
        }
        else
        {
            MUD::parseConsoleCommand(buf);
        }
    }

    MUD::shutdown();

    return 0;
}