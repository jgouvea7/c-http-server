#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdio.h>
#include "router.h"

#define DEFAULT_BUFLEN 512

int startSocket() {
    int wVersionRequested = MAKEWORD(2, 2);
    WSADATA wsaData;

    WSAStartup(wVersionRequested, &wsaData);

    int sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sock == INVALID_SOCKET) {
        printf("Error: Socket invalid\n");
        WSACleanup();
        return 1;
    }
    printf("Created socket is succefully.\n");
    return sock;
}


int startBind(int socket) {
    struct sockaddr_in service;
    int namelen = sizeof(service);

    service.sin_family = AF_INET;
    service.sin_addr.s_addr = inet_addr("127.0.0.1");
    service.sin_port = htons(8080);

    int resultBind = bind(socket, (SOCKADDR *) &service, sizeof(service));
    if (resultBind == SOCKET_ERROR) {
        printf("Error: Bind failed.\n");
        WSACleanup();
        return 1;
    }

    printf("Bind is succefully.\n");

    return 0;
}

int listenSocket(int socket) {
    if(listen(socket, SOMAXCONN) == SOCKET_ERROR) {
        printf("Error: Listen failed\n");
        WSACleanup();
        return 1;
    }

    printf("Listenning on socket.\n");
    return 0;
}

int acceptSocket(int socket) {

    int accept_socket = accept(socket, NULL, NULL);
    if(accept_socket == INVALID_SOCKET) {
        printf("Error: Accept failed\n");
        WSACleanup();
    }

    return accept_socket;
}

char* receivedMessage(int socket) {
    char buffer[DEFAULT_BUFLEN], *method, *path;
    int bufferlen = DEFAULT_BUFLEN;
    char data = recv(socket, buffer, bufferlen, 0);
    printf("%s\n", buffer);

    char* request = strtok(buffer, "\r\n");
    if (request != NULL) {
        method = strtok(request, " ");
        path = strtok(NULL, " ");
    }

    return path;
}

void path_request(char *path, int socket) {
    for (int i = 0; i < num_routes; i ++) {
        if (strcmp(path, routes[i].path) == 0) {
            routes[i].handler(socket);
            return;
        }
    }
    printf("404 Not Found\n");
}


int main() {
    int SOCKET_SERVER, SOCKET_ACCEPT;
    char *PATH;
    SOCKET_SERVER = startSocket();
    startBind(SOCKET_SERVER);
    listenSocket(SOCKET_SERVER);
    while (SOCKET_ACCEPT = acceptSocket(SOCKET_SERVER)){
        PATH = receivedMessage(SOCKET_ACCEPT);
        path_request(PATH, SOCKET_ACCEPT);
    }
    
    return 0;
}