#include <gtest/gtest.h>
#include "user_client.h"
#include "httplib.h"
#include "client_mock.h"

TEST(UserClientTest, IdConcatenator) {
  MockClient cli("http://jsonplaceholder.typicode.com");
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
  MockClient cli("http://jsonplaceholder.typicode.com");
  auto userClient = new UserClient(&cli);
  auto user = userClient->getUser(1);
  EXPECT_EQ(1, user->getId());
  EXPECT_STREQ("Leanne Graham", user->getName().c_str());
}
