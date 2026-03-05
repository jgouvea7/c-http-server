# C HTTP Server

A simple HTTP server written in **C** using **Winsock**.  
This project was built to understand how web servers work at a low level, including sockets, HTTP requests, and routing.

## Features

- TCP server using Winsock
- Accepts HTTP connections
- Parses basic HTTP requests
- Simple router for handling different paths
- Sends HTTP responses to clients

## Routes

| Route | Description |
|------|-------------|
| `/` | Returns "BLEEEEEEEEEEEE" |
| `/hello` | Returns "HELLOOOOOOOOOOOOW" |


## How It Works

1. The server creates a TCP socket.
2. It binds to port **8080**.
3. It listens for incoming connections.
4. When a client connects, the server reads the HTTP request.
5. The router determines which handler should respond.
6. The handler sends an HTTP response back to the client.

## Build

Compile using **gcc**:

```bash
    gcc server.c router.c -o server -lws2_32
```

##Run
```bash
    ./server
```

## The server will start on:
```bash
    http://localhost:8080
```

## Test

Using a browser:
```bash
    http://localhost:8080
    http://localhost:8080/hello
```

Or using curl

```bash
    curl localhost:8080
    curl localhost:8080/hello
```

## Purpose

- This project was created for learning purposes to explore:

- Low level networking

- Socket programming

- HTTP protocol fundamentals

- Building a minimal web server from scratch