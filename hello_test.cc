#include <gtest/gtest.h>
#include "user_client.h"
#include "httplib.h"
#include "client_mock.h"
#include "gclient_mock.hpp"
#include <string>

using ::testing::Return;
using ::testing::_;
using namespace httplib;

httplib::Result simpleReturn(const std::string &responseBody) {
    std::unique_ptr<Response> response = std::make_unique<Response>();
    response->status = 200;
    response->body = responseBody;
    return httplib::Result(std::move(response), Error::Success);
}

TEST(UserClientTest, IdConcatenator) {
  GMockClient cli("http://jsonplaceholder.typicode.com");
  auto userClient = new UserClient(&cli);
  const std::string userUrl = userClient->getUrlForUserId(1);
  EXPECT_STREQ("/users?id=1", userUrl.c_str());
}

TEST(UserClientTest, UserClientIntegrationNotFound) {
  MockClient cli("http://jsonplaceholder.typicode.com");
  auto userClient = new UserClient(&cli);
  auto user = userClient->getUser(100);
  EXPECT_EQ(nullptr, user);
}

TEST(UserClientTest, UserClientIntegrationFirstUser) {
  GMockClient cli("http://jsonplaceholder.typicode.com");

  const std::string urlFirstUser("/users?id=1");
  EXPECT_CALL(cli, Get(urlFirstUser, _))
     .WillOnce(Return(simpleReturn("[{\"id\": 1, \"name\": \"Leanne Graham\"}]")));

  const std::string urlSecondUser("/users?id=2");
  EXPECT_CALL(cli, Get(urlSecondUser, _))
     .WillOnce(Return(simpleReturn("[{\"id\": 2, \"name\": \"Andrei\"}]")));

  const std::string urlThirdUser("/users?id=3");
  EXPECT_CALL(cli, Get(urlThirdUser, _))
     .WillOnce(Return(simpleReturn("[{\"id\": 3, \"name\": \"Miruna\"}]")));

  auto userClient = new UserClient(&cli);

  auto user = userClient->getUser(1);
  EXPECT_EQ(1, user->getId());
  EXPECT_STREQ("Leanne Graham", user->getName().c_str());

  user = userClient->getUser(2);
  EXPECT_EQ(2, user->getId());
  EXPECT_STREQ("Andrei", user->getName().c_str());
}
