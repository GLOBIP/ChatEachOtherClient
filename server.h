#pragma once
#include <string>
class Server {

public:
  std::string readValue(int socket);
  int initilizeNetwork();
  void closeNetwork(int socket);
};
class files {
public:
  void sendFile(std::string message);
  void readFile();
};
class GUI {
  files myfiles;

public:
  void guiFunc(Server &Internet, int socket);
};
