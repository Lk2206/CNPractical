#include <iostream>
#include <winsock2.h>
#include <cmath>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8081);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));
    listen(serverSocket, 1);

    cout << "Server waiting for client..." << endl;

    SOCKET clientSocket = accept(serverSocket, NULL, NULL);

    int choice;
    double a, b, result = 0;

    recv(clientSocket, (char*)&choice, sizeof(choice), 0);
    recv(clientSocket, (char*)&a, sizeof(a), 0);

    if (choice >= 1 && choice <= 4) {
        recv(clientSocket, (char*)&b, sizeof(b), 0);
    }

    switch (choice) {
        case 1:
            result = a + b;
            break;

        case 2:
            result = a - b;
            break;

        case 3:
            result = a * b;
            break;

        case 4:
            if (b == 0) {
                result = 0;
                cout << "Division by zero!" << endl;
            } else {
                result = a / b;
            }
            break;

        case 5:
            result = sin(a * 3.14159265 / 180);
            break;

        case 6:
            result = cos(a * 3.14159265 / 180);
            break;

        case 7:
            result = tan(a * 3.14159265 / 180);
            break;

        default:
            result = 0;
            break;
    }

    send(clientSocket, (char*)&result, sizeof(result), 0);

    cout << "Calculation completed." << endl;

    closesocket(clientSocket);
    closesocket(serverSocket);
    WSACleanup();

    return 0;
}