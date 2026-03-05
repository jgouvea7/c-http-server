#ifndef ROUTER_H
#define ROUTER_H

typedef void (*handleFunc)(int);

typedef struct {
    char *path;
    handleFunc handler;
} Route;

extern Route routes[];
extern int num_routes;

#endif