/*
 * A quotes server written in C. It answers GET /quotes and GET /quotes/<n>
 * on port 3000. The quotes come from libquotes, a shared library that is
 * installed next to the server.
 */

#include "quotes.h"

#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 3000

static void respond(int client, int status, const char *reason, const char *body) {
  char header[256];
  int len = snprintf(header, sizeof(header),
                     "HTTP/1.1 %d %s\r\n"
                     "Content-Type: application/json\r\n"
                     "Content-Length: %zu\r\n"
                     "Connection: close\r\n"
                     "\r\n",
                     status, reason, strlen(body));
  write(client, header, (size_t)len);
  write(client, body, strlen(body));
}

static void handle(int client) {
  char request[1024];
  ssize_t n = read(client, request, sizeof(request) - 1);
  if (n <= 0) {
    return;
  }
  request[n] = '\0';

  char method[8], target[256];
  if (sscanf(request, "%7s %255s", method, target) != 2 || strcmp(method, "GET") != 0) {
    respond(client, 400, "Bad Request", "{\"error\":\"Only GET allowed\"}");
    return;
  }

  if (strcmp(target, "/quotes") == 0) {
    respond(client, 200, "OK", quotes_all());
    return;
  }

  if (strncmp(target, "/quotes/", 8) == 0) {
    char *end;
    unsigned long index = strtoul(target + 8, &end, 10);
    if (end == target + 8 || *end != '\0') {
      respond(client, 400, "Bad Request", "{\"error\":\"Invalid index\"}");
      return;
    }
    const char *quote = quotes_get(index);
    if (quote == NULL) {
      respond(client, 404, "Not Found", "{\"error\":\"Not found\"}");
      return;
    }
    respond(client, 200, "OK", quote);
    return;
  }

  respond(client, 404, "Not Found", "{\"error\":\"Not found\"}");
}

int main(void) {
  const char *path = "quotes.json";
  if (access(path, R_OK) != 0) {
    path = getenv("QUOTES_FILE");
    if (path == NULL) {
      fprintf(stderr, "quotes.json not found in current directory and QUOTES_FILE is not set.\n");
      return 1;
    }
    fprintf(stderr, "quotes.json not found in current directory, trying QUOTES_FILE=%s\n", path);
  }
  if (quotes_load(path) != 0) {
    fprintf(stderr, "Could not load quotes from %s\n", path);
    return 1;
  }

  int server = socket(AF_INET, SOCK_STREAM, 0);
  if (server < 0) {
    perror("socket");
    return 1;
  }
  int reuse = 1;
  setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse));

  struct sockaddr_in addr;
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = htonl(INADDR_ANY);
  addr.sin_port = htons(PORT);

  if (bind(server, (struct sockaddr *)&addr, sizeof(addr)) < 0 || listen(server, 16) < 0) {
    perror("bind/listen");
    return 1;
  }
  printf("Server listening on http://localhost:%d\n", PORT);
  fflush(stdout);

  for (;;) {
    int client = accept(server, NULL, NULL);
    if (client < 0) {
      continue;
    }
    handle(client);
    close(client);
  }
}
