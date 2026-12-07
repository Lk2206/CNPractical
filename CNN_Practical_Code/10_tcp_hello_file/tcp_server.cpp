#include <iostream>
#include <fstream>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));
    listen(serverSocket, 1);

    cout << "Server waiting for client..." << endl;

    SOCKET clientSocket = accept(serverSocket, NULL, NULL);

    // Receive Hello Message
    char buffer[1024];

    int bytes = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);

    if (bytes <= 0) {
        cout << "Client disconnected." << endl;
        closesocket(clientSocket);
        closesocket(serverSocket);
        WSACleanup();
        return 0;
    }

    buffer[bytes] = '\0';

    cout << "Client Message: " << buffer << endl;

    string reply = "Hello Client! Connection Successful.";
    send(clientSocket, reply.c_str(), reply.size(), 0);

    // Receive File
    ofstream file("received.txt", ios::binary);

    cout << "Receiving file..." << endl;

    while ((bytes = recv(clientSocket, buffer, sizeof(buffer), 0)) > 0) {
        file.write(buffer, bytes);
    }

    file.close();

    cout << "File received successfully!" << endl;

    closesocket(clientSocket);
    closesocket(serverSocket);
    WSACleanup();

    return 0;
}