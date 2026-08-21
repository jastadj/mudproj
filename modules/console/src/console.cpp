#include "console.h"

#include <iomanip>
#include <sstream>
#include <fstream>

#include "tools.h"
#include "mud.h"
#include "client.h"

// Statics
Console* Console::m_Instance = nullptr;

Console::Console():
    m_IOSState(nullptr)
{
    // Capture IOS starting state
    m_IOSState.copyfmt(std::cout);

    m_Commands.emplace_back(Command("help", "Show help", Console::doHelp, 0, -1));
    m_Commands.emplace_back(Command("quit", "Quit", Console::doQuit));
    m_Commands.emplace_back(Command("ls", "List files in PWD", Console::doLS));

    m_Commands.emplace_back(Command("client", "Client Menu"));
    m_Commands.back().sub_commands.emplace_back(Command("list", "List clients", &Console::doClientList, 0, 0));
    m_Commands.back().sub_commands.emplace_back(Command("close", "Close client (usage: close <handle>)", &Console::doClientClose, 1, 1));
    m_Commands.back().sub_commands.emplace_back(Command("closeall", "Close all clients", &Console::doClientCloseAll, 0, 0));

}

Console::~Console()
{
}

Console* Console::getInstance()
{
    if (!m_Instance)
    {
        m_Instance = new Console();
    }
    return m_Instance;
}

void Console::parseCommand(std::string cmd_str)
{
    MUD::getInstance();

    if (cmd_str.empty())
    {
        return;
    }

    std::vector<std::string> tokens = Tools::split(cmd_str);

    Command* cmd = findCommand(tokens);

    if (cmd)
    {
        int arg_count = int(tokens.size());

        if (arg_count >= cmd->min_args && (arg_count <= cmd->max_args || cmd->max_args == -1) )
        {
            // Help is a special command
            if (cmd->cmd_str == "help")
            {
                showHelp(tokens);
            }
            else
            {
                // Is this a menu?
                if (isMenu(cmd))
                {
                    showMenu(cmd);
                }
                else if (isCommand(cmd))
                {
                    cmd->func(tokens);
                }
                else
                {
                    std::cout << "Command error: command has sub commands." << std::endl;
                }   
            }
        }
        else
        {
            if (isMenu(cmd) && arg_count)
            {
                std::cout << "Unknown command." << std::endl;
                showMenu(cmd);
            }
            else
            {
                if (arg_count < cmd->min_args)
                {
                    std::cout << "Missing arguments." << std::endl;
                }
                else
                {
                    std::cout << "Too many arguments." << std::endl;
                }
                showCommandHelp(cmd);
            }
        }
    }
    else
    {
        std::cout << "Unknown command.  Try 'help'." << std::endl;
    }

    // Reset cout ios state
    std::cout.copyfmt(m_IOSState);
}

Console::Command* Console::findCommand(std::vector<std::string>& tokens)
{
    Command* last_cmd_found = nullptr;
    std::vector<Command>* commands = &m_Commands;

    while (!tokens.empty())
    {
        bool found = false;
        for (auto i = 0; i < commands->size(); i++)
        {
            if ( (*commands)[i].cmd_str == tokens[0])
            {
                last_cmd_found = &(*commands)[i];
                commands = &last_cmd_found->sub_commands;
                found = true;
                tokens.erase(tokens.begin());
                break;
            }
        }
        if (!found)
        {
            break;
        }
    }
    return last_cmd_found;
}

void Console::showHelp(std::vector<std::string> tokens)
{
    std::vector<Command>* commands = &m_Commands;
    Command* cmd = nullptr;
    if (!tokens.empty())
    {
        cmd = findCommand(tokens);
        if (cmd == nullptr)
        {
            std::cout << "Could not find command." << std::endl;
            return;
        }
        commands = &cmd->sub_commands;
    }

    if (commands)
    {
        if (commands->empty() && isCommand(cmd))
        {
            showCommandHelp(cmd);
        }
        else
        {
            showHelpCommands(*commands);
        }
    }
}

void Console::showHelpCommands(std::vector<Console::Command>& commands)
{
    for (auto& cmd : commands)
    {
        std::cout << std::setw(16) << cmd.cmd_str << " - " << cmd.help_str << std::endl;
    }
}

void Console::showCommandHelp(Command* cmd)
{
    if (isCommand(cmd))
    {
        std::cout << cmd->help_str << std::endl;
    }
}

bool Console::isMenu(Command* cmd)
{
    return (cmd && cmd->func == nullptr && !cmd->sub_commands.empty());
}

bool Console::isCommand(Command* cmd)
{
    return (cmd && cmd->func && cmd->sub_commands.empty());
}

void Console::showMenu(Command* cmd)
{
    if (cmd)
    {
        std::stringstream oss;
        oss << cmd->cmd_str << " menu";
        
        std::cout << std::endl;
        std::cout << Tools::toUpper(oss.str()) << std::endl;
        std::cout << std::string(oss.str().length(), '=') << std::endl;
        std::cout << std::endl;
        showHelpCommands(cmd->sub_commands);
    }
}

// Built-In Dummy Commands
void Console::doHelp(std::vector<std::string> args) {};
void Console::doQuit(std::vector<std::string> args) {}
void Console::doLS(std::vector<std::string> args)
{
    for (auto& file : Tools::getFilesAtPath("."))
    {
        std::cout << file << std::endl;
    }
}

//////////
// CLIENTS

void Console::doClientList(std::vector<std::string> args)
{
    std::vector<Client*> clients = MUD::getInstance()->getClients();
    std::cout << "Clients:" << std::endl;
    for (auto i = 0; i < clients.size(); i++)
    {
        Client* client = clients[i];
        std::cout << "id: " << client->getID() << " idle : " << client->getIdleSeconds() << "s" << " open : " << Tools::getYesNo(client->isOpen()) << std::endl;
    }
    std::cout << "Total Clients: " << clients.size() << std::endl;
}

void Console::doClientClose(std::vector<std::string> args)
{
    int handle = Tools::toInt(args[0]);
    bool result = MUD::getInstance()->closeClient(handle);
}

void Console::doClientCloseAll(std::vector<std::string> args)
{
    MUD::closeAllClients();
}