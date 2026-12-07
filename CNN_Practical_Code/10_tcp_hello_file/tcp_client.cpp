#include <iostream>
#include <fstream>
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

    // Send Hello Message
    string message;

    cout << "Enter message: ";
    getline(cin, message);

    send(clientSocket, message.c_str(), message.size(), 0);

    char buffer[1024];

    int bytes = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);

    if (bytes > 0) {
        buffer[bytes] = '\0';
        cout << "Server Reply: " << buffer << endl;
    }

    // Send File
    string filename;

    cout << "Enter file name: ";
    cin >> filename;

    ifstream file(filename, ios::binary);

    if (!file) {
        cout << "File not found!" << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    cout << "Sending file..." << endl;

    while (file.read(buffer, sizeof(buffer)) || file.gcount() > 0) {
        int total = 0;
        int size = static_cast<int>(file.gcount());

        while (total < size) {
            int sent = send(clientSocket, buffer + total, size - total, 0);

            if (sent <= 0) {
                cout << "File transfer failed!" << endl;
                file.close();
                closesocket(clientSocket);
                WSACleanup();
                return 1;
            }

            total += sent;
        }
    }

    file.close();

    shutdown(clientSocket, SD_SEND);

    cout << "File sent successfully!" << endl;

    closesocket(clientSocket);
    WSACleanup();

    return 0;
}