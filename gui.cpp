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

  struct FirstIpWindow {
    int height = 10;
    int width = 30;
    int starty = (LINES - height) / 2; /* Calculating for a center placement */
    int startx = (COLS - width) / 2;   /* of the window		*/
    const char *message1 = "Welcome to Server";
    const char *message2 = "Press a key to continue";
  };
  WINDOW *my_win;

  FirstIpWindow VarsWindow;

  refresh();
  my_win = create_newwin(VarsWindow.height, VarsWindow.width, VarsWindow.starty,
                         VarsWindow.startx);
  refresh();
  mvprintw(VarsWindow.starty + 1,
           VarsWindow.startx + strlen(VarsWindow.message1) / 2,
           VarsWindow.message1);
  mvprintw(VarsWindow.starty + 2,
           VarsWindow.startx + strlen(VarsWindow.message2) / 6,
           VarsWindow.message2);
  getch();
  myWindowProgram.destroy_win(my_win);
}

// MAIN WINDOW
void putText(windowShowProgra &myWindowProgram, WindowParts *windowVariables,
             int height, std::string message, WINDOW *&new_win,
             windowFileRelated &WindowRelated) {
  new_win = myWindowProgram.create_newwin(
      windowVariables->upper_window_height, windowVariables->width,
      windowVariables->starty, windowVariables->startx);
  WindowRelated.putReadIntoScreen(message, height, windowVariables, new_win);
  wrefresh(new_win);
}
void makeMainWindow(Server &Internet, windowFileRelated &WindowRelated,
                    int socket, files &myfiles,
                    windowShowProgra &myWindowProgram) {

  WINDOW *new_win;
  WINDOW *under_win;
  WindowParts windowVariables;
  WindowParts *cptr = &windowVariables;
  int writeHeigth = LINES - 6;
  curs_set(0);
  std::string sendMessage = "";
  short writeMessage{1};
  int textHeight = windowVariables.height - 15;
  refresh();
  putText(myWindowProgram, cptr, textHeight, sendMessage, new_win,
          WindowRelated);
  under_win =
      create_newwin(windowVariables.under_window_height, windowVariables.width,
                    windowVariables.height, windowVariables.startx);
  nodelay(new_win, true);
  wrefresh(new_win);

  wrefresh(new_win);
  while (writeMessage) {
    // read server input
    std::string message1 = Internet.readValue(socket);
    if (!message1.empty()) {
      myfiles.sendFileServer(message1);
    } // write input from keyboard
    myWindowProgram.catchKeyboard(windowVariables, sendMessage, writeMessage,
                                  under_win);
    if (writeMessage == 2) {
      myfiles.sendFileClient(sendMessage);

      myWindowProgram.destroy_win(new_win);
      putText(myWindowProgram, cptr, textHeight, sendMessage, new_win,
              WindowRelated);
      writeMessage = 1;
      sendMessage = "";
    }

    wclrtoeol(under_win);
    wrefresh(under_win);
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
