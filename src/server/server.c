#include <arpa/inet.h>
#include <errno.h>
#include <netinet/in.h>
#include <signal.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

/// Classic ping server for sample
#define PORT 8080
#define BUFFER_SIZE 1024

static volatile sig_atomic_t running = 1;

void handle_signal(int sig) {
  (void)sig;
  running = 0;
}

int main(void) {
  int server_fd = -1;
  int client_fd = -1;

  struct sockaddr_in server_addr;
  struct sockaddr_in client_addr;
  socklen_t client_len = sizeof(client_addr);

  char buffer[BUFFER_SIZE];

  signal(SIGINT, handle_signal);
  signal(SIGTERM, handle_signal);

  server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd < 0) {
    perror("socket");
    return EXIT_FAILURE;
  }

  int opt = 1;
  if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
    perror("setsockopt");
    close(server_fd);
    return EXIT_FAILURE;
  }

  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);

  if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) <
      0) {
    perror("bind");
    close(server_fd);
    return EXIT_FAILURE;
  }

  if (listen(server_fd, 10) < 0) {
    perror("listen");
    close(server_fd);
    return EXIT_FAILURE;
  }

  printf("Ping server listening on port %d\n", PORT);

  while (running) {
    client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);

    if (client_fd < 0) {
      if (errno == EINTR) {
        continue;
      }

      perror("accept");
      break;
    }

    ssize_t received = recv(client_fd, buffer, BUFFER_SIZE - 1, 0);

    if (received < 0) {
      perror("recv");
      close(client_fd);
      continue;
    }

    buffer[received] = '\0';

    printf("Received: %s\n", buffer);

    const char *response = "pong\n";

    ssize_t sent = send(client_fd, response, strlen(response), 0);

    if (sent < 0) {
      perror("send");
    }

    close(client_fd);
  }

  close(server_fd);

  printf("Server shutting down\n");

  return EXIT_SUCCESS;
}
