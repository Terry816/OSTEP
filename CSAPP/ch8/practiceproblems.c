#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void unix_error(char *msg) {
  fprintf(stderr, "%s: %s\n", msg, strerror(errno));
  exit(0);
}

pid_t Fork(void) {
  pid_t pid;
  if ((pid = fork()) < 0) {
    unix_error("Fork Error");
  }
  return pid;
}

void sigint_handler(int sig) {
  printf("this is sig: %d\n", sig);
  return;
}

unsigned int snooze(unsigned int secs) {
  unsigned int rc = sleep(secs);
  printf("Slept for %u of %u secs.\n", secs - rc, secs);
  return rc;
}

int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(stderr, "usage: %s <secs>\n", argv[0]);
  }

  printf("Hello we are going to begin the snooze protocol. Hit Ctrl + C to "
         "stop it\n");
  if (signal(SIGINT, sigint_handler) == SIG_ERR) {
    unix_error("signal error");
  }
  snooze(atoi(argv[1]));

  return 0;
}