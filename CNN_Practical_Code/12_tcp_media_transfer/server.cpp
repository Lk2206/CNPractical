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
    serverAddr.sin_port = htons(8082);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));
    listen(serverSocket, 1);

    cout << "Server waiting for client..." << endl;

    SOCKET clientSocket = accept(serverSocket, NULL, NULL);

    char filename[100];
    int bytes = recv(clientSocket, filename, sizeof(filename) - 1, 0);

    if (bytes <= 0) {
        cout << "Filename not received!" << endl;
        closesocket(clientSocket);
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    filename[bytes] = '\0';

    ofstream file(filename, ios::binary);

    if (!file) {
        cout << "Cannot create file!" << endl;
        closesocket(clientSocket);
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    char buffer[1024];

    cout << "Receiving file: " << filename << endl;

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