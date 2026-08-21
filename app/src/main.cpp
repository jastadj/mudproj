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

    MUD* mud = MUD::getInstance();
    mud->start();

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
            mud->parseConsoleCommand(buf);
        }
    }

    mud->shutdown();

    return 0;
}