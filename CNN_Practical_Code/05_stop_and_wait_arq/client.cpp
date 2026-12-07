#include <iostream>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(clientSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));

    int n;
    cout << "Enter number of frames: ";
    cin >> n;

    char buffer[100];

    for (int i = 1; i <= n; i++) {
        string frame = "Frame " + to_string(i);

        send(clientSocket, frame.c_str(), frame.size(), 0);

        int bytes = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);

        if (bytes <= 0)
            break;

        buffer[bytes] = '\0';

        cout << "Acknowledgement: " << buffer << endl;
    }

    send(clientSocket, "END", 3, 0);

    closesocket(clientSocket);
    WSACleanup();

    return 0;
}