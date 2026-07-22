#pragma once
#include <string>
class Server {

public:
  std::string readValue(int socket);
  int initilizeNetwork();
  void closeNetwork(int socket);
};

class GUI {
public:
  void guiFunc(Server &Internet, int socket);
};
