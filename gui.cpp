#include "server.h"
#include <cstring>
#include <ncurses.h>
#include <string>
WINDOW *create_newwin(int height, int width, int starty, int startx) {
  WINDOW *local_win;

  local_win = newwin(height, width, starty, startx);
  box(local_win, 0, 0); /* 0, 0 gives default characters
                         * for the vertical and horizontal
                         * lines			*/
  wrefresh(local_win);  /* Show that box 		*/

  return local_win;
}

void makeWindow(windowShowProgra &myWindowProgram) {
  WINDOW *my_win;
  int startx, starty, width, height;
  int ch;
  height = 10;
  width = 30;
  starty = (LINES - height) / 2; /* Calculating for a center placement */
  startx = (COLS - width) / 2;   /* of the window		*/

  refresh();
  my_win = create_newwin(height, width, starty, startx);
  refresh();
  const char *message1 = "Welcome to Server";
  mvprintw(starty + 1, startx + strlen(message1) / 2, message1);
  const char *message2 = "Press a key to continue";
  mvprintw(starty + 2, startx + strlen(message2) / 6, message2);
  getch();
  myWindowProgram.destroy_win(my_win);
}

// MAIN WINDOW

void makeMainWindow(Server &Internet, windowFileRelated &WindowRelated,
                    int socket, files &myfiles,
                    windowShowProgra &myWindowProgram) {

  WINDOW *new_win;
  WINDOW *under_win;
  WindowParts windowVariables;
  WindowParts *cptr = &windowVariables;

  refresh();
  new_win = create_newwin(windowVariables.height, windowVariables.width,
                          windowVariables.starty, windowVariables.startx);
  under_win = create_newwin(5, windowVariables.width, LINES - 5,
                            windowVariables.startx);
  nodelay(under_win, true);
  nodelay(stdscr, true);
  refresh();

  int writeHeigth = LINES - 6;
  curs_set(0);
  std::string sendMessage = "";
  short writeMessage{1};
  while (writeMessage) {
    // read server input
    std::string message1 = Internet.readValue(socket);
    if (!message1.empty()) {
      myfiles.sendFileServer(message1);
      WindowRelated.putReadIntoScreen(message1, writeHeigth, cptr);
    } // write input from keyboard
    myWindowProgram.catchKeyboard(windowVariables.startx, LINES - 3,
                                  sendMessage, writeMessage);
    if (writeMessage == 2) {
      myfiles.sendFileClient(sendMessage);

      WindowRelated.putReadIntoScreen(sendMessage, writeHeigth, cptr);
      writeMessage = 1;
      sendMessage = "";
    }

    refresh();
  }

  // drawOnScreen(right, writeHeigth, "Hello Server");
  // writeHeigth -= 3;

  getch();
  myWindowProgram.destroy_win(under_win);
  myWindowProgram.destroy_win(new_win);
}

void GUI::guiFunc(Server &Internet, int socket) {
  initscr();
  noecho();
  makeWindow(myWindowProgram);
  makeMainWindow(Internet, myWindow, socket, myfiles, myWindowProgram);

  endwin();
}
