#include "router.h"
#include <stdio.h>
#include <string.h>
#include <winsock2.h>

void handle_home(int socket) {
    FILE *file = fopen("public/index.html", "rb");
    fseek(file,0,SEEK_END);
    size_t length_body = ftell(file);
    rewind(file);

    char *body = malloc(length_body + 1);

    fread(body, 1, length_body, file);
    body[length_body] = '\0';

    fclose(file);

    char header[256];
    snprintf(header, sizeof(header),
             "HTTP/1.1 200 OK\r\n"
             "Content-Type: text/html\r\n"
             "Content-Length: %zu\r\n"
             "Connection: close\r\n"
             "\r\n",
             length_body);
    
    send(socket, header, strlen(header), 0);
    send(socket, body, length_body, 0);
    closesocket(socket);
}

void handle_css(int socket) {
    FILE *file = fopen("public/style.css", "rb");
    fseek(file, 0, SEEK_END);
    size_t length_body = ftell(file);
    rewind(file);

    char *body = malloc(length_body + 1);

    fread(body, 1, length_body, file);
    body[length_body] = '\0';

    fclose(file);

    char header[256];
    snprintf(header, sizeof(header),
             "HTTP/1.1 200 OK\r\n"
             "Content-Type: text/css\r\n"
             "Content-Length: %zu\r\n"
             "Connection: close\r\n"
             "\r\n",
             length_body);

    send(socket, header, strlen(header), 0);
    send(socket, body, length_body, 0);

    closesocket(socket);
    free(body);
}

void handle_error(int socket) {
    FILE *file = fopen("public/notfound.html", "rb");
    fseek(file, 0, SEEK_END);
    size_t length_body = ftell(file);
    rewind(file);

    char *body = malloc(length_body + 1);

    fread(body, 1, length_body, file);
    body[length_body] = '\0';

    fclose(file);

    char header[256];
    snprintf(header, sizeof(header),
             "HTTP/1.1 404 Not Found\r\n"
             "Content-Type: text/html\r\n"
             "Content-Length: %zu\r\n"
             "Connection: close\r\n"
             "\r\n",
             length_body);

    send(socket, header, strlen(header), 0);
    send(socket, body, length_body, 0);

    closesocket(socket);
    free(body);
}


Route routes[] = {
    {"/", handle_home},
    {"/style.css", handle_css},
    {"", handle_error}
};

int num_routes = sizeof(routes) / sizeof(Route);