#include "server.h"
#include <arpa/inet.h>
#include <cstring>
#include <iostream>
#include <ncurses.h>
#include <netinet/in.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
int Server::initilizeNetwork(int port, const char *addressIP) {

  int clientSocket = socket(AF_INET, SOCK_STREAM, 0);

  // specifying address
  sockaddr_in serverAddress;
  serverAddress.sin_family = AF_INET;

  serverAddress.sin_port = htons(port);
  serverAddress.sin_addr.s_addr = inet_addr(addressIP);

  // sending connection request
  int connection = connect(clientSocket, (struct sockaddr *)&serverAddress,
                           sizeof(serverAddress));
  std::string message = "Connected to ";
  message += addressIP;
  mvprintw(1, 1, message.c_str());
  refresh();

  if (connection == -1)
    clientSocket = -1;

  return clientSocket;
}
void Server::closeNetwork(int clientSocket) { close(clientSocket); }
void Server::sendValue(int socket, const char *message) {
  send(socket, message, strlen(message), 0);
}
std::string Server::readValue(int socket) {
  char buffer[1024] = {0};
  ssize_t recieve = recv(socket, buffer, sizeof(buffer), MSG_DONTWAIT);
  std::string StringBuffer = buffer;
  return StringBuffer;
}
std::string Server::catchInput(WINDOW *my_win, int depent) {
  int letter;
  std::string message;
  while (true) {
    letter = getch();
    if (letter == 10 || letter == KEY_ENTER) {
      std::string messageOutput = "Selected: ";
      messageOutput += message;
      mvwprintw(my_win, depent, 3, messageOutput.c_str());
      wrefresh(my_win);
      return message;
    } else if (letter == 127 || letter == KEY_BACKSPACE) {
      message.pop_back();
    } else if (letter >= 32 && letter <= 127) {
      message.push_back(letter);
    }
    mvwprintw(my_win, depent, 3, message.c_str());
    wrefresh(my_win);
  }
  clrtoeol();
}
