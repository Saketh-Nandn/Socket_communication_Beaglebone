/*
  TCP Socket Server — C (runs on BeagleBone Black)
  -------------------------------------------------
  This is the server side of a simple client-server message exchange
  over TCP/IP. It runs on the BeagleBone Black (any Linux-based board
  works the same way, since this uses standard POSIX sockets).

  It listens on a fixed port, accepts one client connection at a time,
  and then goes back and forth exchanging text messages with that
  client until either side sends "exit".

  Compile on the BeagleBone Black:
      gcc server.c -o server

  Run it:
      ./server
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 5050
#define BUFFER_SIZE 1024

int main() {
    int serverSocket, clientSocket;
    struct sockaddr_in serverAddr, clientAddr;
    socklen_t clientAddrLen = sizeof(clientAddr);
    char buffer[BUFFER_SIZE];

    // 1. Create the TCP socket
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket < 0) {
        perror("Failed to create socket");
        exit(EXIT_FAILURE);
    }

    // Allow quick restart of the server on the same port (avoids
    // "Address already in use" errors if you rerun it right after stopping it)
    int opt = 1;
    setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    // 2. Bind the socket to an address and port
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY; // listen on all network interfaces
    serverAddr.sin_port = htons(PORT);

    if (bind(serverSocket, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) < 0) {
        perror("Bind failed");
        close(serverSocket);
        exit(EXIT_FAILURE);
    }

    // 3. Start listening for incoming connections
    if (listen(serverSocket, 1) < 0) {
        perror("Listen failed");
        close(serverSocket);
        exit(EXIT_FAILURE);
    }

    printf("Server is up and listening on port %d...\n", PORT);
    printf("Waiting for a client to connect...\n");

    // 4. Accept a client connection (this blocks until someone connects)
    clientSocket = accept(serverSocket, (struct sockaddr *)&clientAddr, &clientAddrLen);
    if (clientSocket < 0) {
        perror("Accept failed");
        close(serverSocket);
        exit(EXIT_FAILURE);
    }

    printf("Client connected from %s\n", inet_ntoa(clientAddr.sin_addr));

    // 5. Message exchange loop
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);

        // Receive a message from the client
        int bytesReceived = recv(clientSocket, buffer, BUFFER_SIZE - 1, 0);
        if (bytesReceived <= 0) {
            printf("Client disconnected.\n");
            break;
        }

        printf("Client says: %s\n", buffer);

        if (strncmp(buffer, "exit", 4) == 0) {
            break;
        }

        // Send a reply back to the client
        printf("Server reply: ");
        fgets(buffer, BUFFER_SIZE, stdin);
        buffer[strcspn(buffer, "\n")] = '\0'; // strip the trailing newline
        strcat(buffer, "\n"); // Client.java reads with readLine(), which needs a line terminator

        send(clientSocket, buffer, strlen(buffer), 0);

        if (strncmp(buffer, "exit", 4) == 0) {
            break;
        }
    }

    // 6. Clean up
    close(clientSocket);
    close(serverSocket);
    printf("Server shut down.\n");
    return 0;
}
