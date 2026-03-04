#include "user_client.h"
#include "httplib.h"
#include "user.h"
#include <string>
#include <iostream>
#include "json.hpp"
using json = nlohmann::json;

UserClient::UserClient(httplib::Client* client) {
    this->client = client;
}

const std::string UserClient::getUrlForUserId(int userId) {
    return std::string("/users?id=") + std::to_string(userId);
}

User* UserClient::getUser(int userId) {
    if (auto res = this->client->Get(this->getUrlForUserId(userId))) {
      if(res->status != 200) {
          return nullptr;
      }
      std::string body = res->body;
      if(body.compare("[]") == 0) {
          return nullptr;
      }
      std::cout << body << std::endl;

      json data = json::parse(body);
      return new User(data[0]["id"], std::string(data[0]["name"]));
    }
    return nullptr;
}

