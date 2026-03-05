#include "router.h"
#include <stdio.h>
#include <string.h>
#include <winsock2.h>

void handle_home(int socket) {
    char *sendMessage = "HTTP/1.1 200 OK\r\n"
                        "Content-Type: text/plain\r\n"
                        "\r\n"
                        "BLEEEEEEEEEEEE";
    send(socket, sendMessage, strlen(sendMessage), 0);
    closesocket(socket);
}

void handle_hello(int socket) {
    char *sendMessage = "HTTP/1.1 200 OK\r\n"
                        "Content-Type: text/plain\r\n"
                        "\r\n"
                        "HELLLLLOOOOOOOOOOOOOOOOOW";
    send(socket, sendMessage, strlen(sendMessage), 0);
    closesocket(socket);
}

Route routes[] = {
    {"/", handle_home},
    {"/hello", handle_hello}
};

int num_routes = sizeof(routes) / sizeof(Route);