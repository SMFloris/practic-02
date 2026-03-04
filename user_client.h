#pragma once

#include "user.h"
#include <string>
#include "httplib.h"

class UserClient {
    private:
        httplib::Client* client;
    public:
        UserClient(httplib::Client* client);
        const std::string getUrlForUserId(int userId);
        User* getUser(int userId);
};
