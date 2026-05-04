#pragma once
#include <string>
#include <unordered_set>

class User {
public:
    int id;
    std::string name;
    std::unordered_set<std::string> interests;

    User(int id, std::string name) {
        this->id = id;
        this->name = name;
    }
};