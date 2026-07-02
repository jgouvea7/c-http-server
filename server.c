#include <winsock2.h>
#include <ws2tcpip.h>
#include <sys/time.h>
#include <sys/types.h>
#include <stdio.h>
#include <unistd.h>
#include "router.h"

#define DEFAULT_BUFLEN 512

void *get_in_addr(struct sockaddr *sa) {
    if (sa->sa_family == AF_INET) {
        return &(((struct sockaddr_in*)sa)->sin_addr);
    }

    return &(((struct sockaddr_in6*)sa)->sin6_addr);
}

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

char* receivedMessage(int socket) {
    static char buffer[DEFAULT_BUFLEN + 1];
    char *method, *path = NULL;
    int bufferlen = DEFAULT_BUFLEN;

    int nbytes = recv(socket, buffer, bufferlen, 0);
    if (nbytes <= 0) return NULL;

    buffer[nbytes] = '\0';
    printf("%s\n", buffer);

    char* request = strtok(buffer, "\r\n");
    if (request != NULL) {
        method = strtok(request, " ");
        path = strtok(NULL, " ");
    }

    return path;
}

void pathRequest(char *path, int socket) {
    for (int i = 0; i < num_routes; i++) {
        if (strcmp(path, routes[i].path) == 0) {
            routes[i].handler(socket);
            return;
        }
    }
    routes[num_routes - 1].handler(socket);
}



int main() {
    fd_set master;
    fd_set read_fds;
    socklen_t addrlen;
    struct sockaddr_storage remoteaddr;
    int SOCKET_SERVER, SOCKET_ACCEPT;
    int fdmax, newfd, nbytes;
    char buf[256];
    char *PATH;

    SOCKET_SERVER = startSocket();
    startBind(SOCKET_SERVER);
    listenSocket(SOCKET_SERVER);

    fdmax = SOCKET_SERVER;
    FD_ZERO(&master);
    FD_ZERO(&read_fds);
    FD_SET(SOCKET_SERVER, &master);

    while (TRUE){
        read_fds = master;
        
        select(fdmax+1, &read_fds, NULL, NULL, NULL);

        for(int i = 0; i <= fdmax; i++) {

            if(FD_ISSET(i, &read_fds)) {
                if(i == SOCKET_SERVER) {
                    newfd = accept(SOCKET_SERVER, (struct sockaddr *)&remoteaddr, &addrlen);

                    if (newfd == -1) {
                        perror("accept");
                        continue;
                    }

                    FD_SET(newfd, &master);

                    if(newfd > fdmax) 
                        fdmax = newfd;
                    
                } else {
                    PATH = receivedMessage(i);

                    if(PATH == NULL) {
                        closesocket(i);
                        FD_CLR(i, &master);
                    } else {
                        pathRequest(PATH, i);
                        closesocket(i);
                        FD_CLR(i, &master);
                    }
                }
            }
        }
    }
}