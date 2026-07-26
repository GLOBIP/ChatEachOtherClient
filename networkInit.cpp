#include "server.h"
#include <arpa/inet.h>
#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
int Server::initilizeNetwork() {

  int clientSocket = socket(AF_INET, SOCK_STREAM, 0);

  // specifying address
  sockaddr_in serverAddress;
  serverAddress.sin_family = AF_INET;
  long port = 49158;
  std::cout << "current: " << port << '\n';
  std::cin >> port;
  serverAddress.sin_port = htons(port);
  serverAddress.sin_addr.s_addr = INADDR_ANY;

  // sending connection request
  connect(clientSocket, (struct sockaddr *)&serverAddress,
          sizeof(serverAddress));
  const char *hello = "hello";
  send(clientSocket, hello, strlen(hello), 0);
  return clientSocket;
}
void Server::closeNetwork(int clientSocket) {
  const char *messageEnd = "Bye";
  send(clientSocket, messageEnd, strlen(messageEnd), 0);
  close(clientSocket);
}
void Server::sendValue(int socket, const char *message) {
  send(socket, message, strlen(message), 0);
}
std::string Server::readValue(int socket) {
  char buffer[1024] = {0};
  ssize_t recieve = recv(socket, buffer, sizeof(buffer), MSG_DONTWAIT);
  std::string StringBuffer = buffer;
  return StringBuffer;
}
