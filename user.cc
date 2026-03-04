#include "user.h"

User::User(int id, std::string name) {
    this->id = id;
    this->name = name;
}

int User::getId() {
    return this->id;
}
const std::string User::getName() {
    return this->name;
}

