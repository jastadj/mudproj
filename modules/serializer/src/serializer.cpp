#include "serializer.h"

#include <fstream>
#include <sstream>
#include <nlohmann/json.hpp>

#include "mud.h"
#include "user.h"
#include "logger.h"
#include "tools.h"

bool Serializer::save(std::string filename)
{
    bool result = false;

    nlohmann::json doc;
    
    // Save Account Data
    std::vector<nlohmann::json> users;
    User::m_UsersMutex.lock();
    for (auto& user : User::m_Users)
    {
        nlohmann::json ujson;
        ujson["username"] = user.m_Username;
        ujson["password"] = user.m_Password;
        ujson["created_epoch_s"] = user.m_CreationEpoch_s;
        users.emplace_back(ujson);
    }
    User::m_UsersMutex.unlock();
    doc["mud"]["users"] = users;

    std::ofstream ofile(filename, std::ios::out);
    if (ofile.is_open())
    {
        ofile << doc << std::endl;
        ofile.flush();
        ofile.close();
        
        LOG_INFO("Data saved to " << filename);

        result = true;
    }
    return result;
}

bool Serializer::load(std::string filename)
{
    bool result = false;
    if (!Tools::fileExists(filename))
    {
        LOG_ERROR("Unable to load '" << filename << "': doesn't exist.");
        return false;
    }

    // Read File Content to Buffer
    std::ifstream ifile(filename, std::ios::in);
    if (!ifile.is_open())
    {
        LOG_ERROR("Unable to load '" << filename << "': error opening file.");
        return false;
    }
    std::ostringstream sstr;
    sstr << ifile.rdbuf();
    // Close File
    ifile.close();

    ///////
    // JSON

    // Parse file content to JSON doc
    if (!nlohmann::json::accept(sstr.str()))
    {
        LOG_ERROR("Unable to load '" << filename << "': error parsing JSON.");
        return false;
    }
    nlohmann::json doc = nlohmann::json::parse(sstr.str());
    if (!doc.contains("mud"))
    {
        LOG_ERROR("Unable to load '" << filename << "': missing JSON body.");
        return false;
    }
    nlohmann::json jmud = doc["mud"];

    // Users
    User::m_UsersMutex.lock();
    User::m_Users.clear();
    if (jmud.contains("users") && jmud["users"].is_array())
    {
        for (auto& juser : jmud["users"])
        {
            if (juser.contains("username") && juser["username"].is_string() && juser.contains("password") && juser["password"].is_string())
            {
                User newuser(juser["username"], juser["password"]);
                if (juser.contains("created_epoch_s") && juser["created_epoch_s"].is_number_unsigned())
                {
                    newuser.m_CreationEpoch_s = juser["created_epoch_s"];
                }
                // Done
                User::m_Users.emplace_back(newuser);
            }
            
        }
    }
    User::m_UsersMutex.unlock();
    
    return true;
}