#include <linux/input.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void voice(char *filename) {
  char *command = "mpg123 -q ./ex-voice/";
  char full_command[strlen(command) + strlen(filename) + 1];
  sprintf(full_command, "%s%s &", command, filename);
  system(full_command);
}

int main(void) {
  bool exit_flag = false;
  char *filename;
  while (!exit_flag) {

    struct input_event event;
    if (read(0, &event, sizeof(event)) != sizeof(event)) {
      exit(EXIT_FAILURE);
    }

    if (event.type != EV_KEY || event.value != 1) {
      continue;
    }

    switch (event.code) {
    case KEY_ESC:
      filename = "esc.mp3";
      voice(filename);
      printf("ESC pressed\n");
      exit_flag = true;
      break;
    case KEY_BACKSPACE:
      filename = "bs.mp3";
      voice(filename);
      break;
    case KEY_ENTER:
      filename = "enter.mp3";
      voice(filename);
      break;
    default:
      system("mpg123 --quiet \"$(find ./voice | shuf -n 1)\" &");
    }
  }
}
