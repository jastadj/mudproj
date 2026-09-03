#ifndef MUD_SERIALIZER_H
#define MUD_SERIALIZER_H

#include <string>

class Serializer
{
public:
    Serializer() = delete;

    static bool save(std::string filename);
    static bool load(std::string filename);

};

#endif