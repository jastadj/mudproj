#ifndef MUD_USER_H
#define MUD_USER_H

#include <string>
#include <vector>
#include <mutex>

class User
{
public:
    User(std::string username, std::string password);

    static bool exists(std::string username);
    static const User* addUser(std::string username, std::string password);
    static int getUserCount();
    static const User* getUser(std::string username);
    static const User* getUser(std::size_t index);

    static bool validUsername(std::string username);
    static bool validPassword(std::string password);


    std::string getUsername() const;
    bool validCredential(std::string password) const;
    unsigned long long getCreationEpoch_s() const;

private:
    static std::mutex m_UsersMutex;
    static std::vector<User> m_Users;

    std::string m_Username;
    std::string m_Password;
    unsigned long long m_CreationEpoch_s;

    friend class Serializer;
    friend class MUD;
};

#endif