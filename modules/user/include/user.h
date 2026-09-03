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
    static bool createUser(std::string username, std::string password);
    static int getUserCount();
    static const User* getUser(std::string username);
    static const User* getUser(std::size_t index);

    static bool validUsername(std::string username);
    static bool validPassword(std::string password);


    std::string getUsername() const;
    bool validCredential(std::string password) const;

private:
    static std::mutex m_UsersMutex;
    static std::vector<User> m_Users;

    std::string m_Username;
    std::string m_Password;

    friend class Serializer;
};

#endif