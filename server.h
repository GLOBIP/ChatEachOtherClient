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
  void sendFileServer(std::string message);
  void sendFileClient(std::string message);
  void readFile();
};
class windowFileRelated {
public:
  void putReadIntoScreen(std::string message, int left, int right, int &starty);
  void drawOnScreen(int startx, int starty, const char *msg);
};
class GUI {
  files myfiles;
  windowFileRelated myWindow;

public:
  void guiFunc(Server &Internet, int socket);
};
