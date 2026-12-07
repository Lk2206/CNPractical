
#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

void detectAndCorrect(string code) {

    int h[8] = {0};

    for (int i = 1; i <= 7; i++)
        h[i] = code[i - 1] - '0';

    int s1 = h[1] ^ h[3] ^ h[5] ^ h[7];
    int s2 = h[2] ^ h[3] ^ h[6] ^ h[7];
    int s4 = h[4] ^ h[5] ^ h[6] ^ h[7];

    int error = s1 + (s2 * 2) + (s4 * 4);

    cout << "\nReceived Code: " << code;

    cout << "\nSyndrome: " << s4 << s2 << s1;

    if (error == 0) {
        cout << "\nNo error detected.";
    }
    else {
        cout << "\nError at position: " << error;

        h[error] ^= 1;

        cout << "\nCorrected Code: ";

        for (int i = 1; i <= 7; i++)
            cout << h[i];
    }

    cout << endl;
}

int main() {

    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (sockaddr*)&server, sizeof(server));

    listen(serverSocket, 1);

    cout << "Waiting for client...\n";

    SOCKET clientSocket = accept(serverSocket, NULL, NULL);

    char buffer[100] = {0};

    int bytes = recv(clientSocket, buffer, sizeof(buffer), 0);

    if (bytes == 7) {
        string code(buffer, bytes);

        detectAndCorrect(code);
    }
    else {
        cout << "Invalid data received.";
    }

    closesocket(clientSocket);
    closesocket(serverSocket);
    WSACleanup();

    return 0;
}