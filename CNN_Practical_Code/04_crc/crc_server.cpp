
#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

const string generator = "1011";

// Function to perform XOR division
string divideCRC(string data, string divisor) {

    for (int i = 0; i <= (int)data.length() -
                            (int)divisor.length(); i++) {

        if (data[i] == '1') {

            for (int j = 0; j < divisor.length(); j++) {

                data[i + j] =
                    (data[i + j] == divisor[j]) ? '0' : '1';
            }
        }
    }

    return data.substr(data.length() - divisor.length() + 1);
}

// Function to check CRC
void checkCRC(string codeword) {

    cout << "\nReceived Codeword: " << codeword;

    string remainder = divideCRC(codeword, generator);

    cout << "\nCRC Remainder: " << remainder;

    if (remainder == string(generator.length() - 1, '0')) {
        cout << "\nNo error detected.";
    }
    else {
        cout << "\nError detected in transmitted data.";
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

    if (clientSocket == INVALID_SOCKET) {
        cout << "Client connection failed.";
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    string codeword;
    char buffer[100];

    // Receive data until newline
    while (true) {

        int bytes = recv(clientSocket, buffer,
                         sizeof(buffer), 0);

        if (bytes <= 0)
            break;

        for (int i = 0; i < bytes; i++) {

            if (buffer[i] == '\n')
                break;

            codeword += buffer[i];
        }

        if (codeword.length() >= 4 &&
            (codeword.length() == 4 ||
             codeword.back() == '0' ||
             codeword.back() == '1')) {
            // Continue until the sender closes the connection.
        }

        // Sender sends one line and closes the connection.
        // Check if a newline was received.
        bool newlineFound = false;

        for (int i = 0; i < bytes; i++) {
            if (buffer[i] == '\n') {
                newlineFound = true;
                break;
            }
        }

        if (newlineFound)
            break;
    }

    if (codeword.length() >= generator.length()) {
        checkCRC(codeword);
    }
    else {
        cout << "Invalid codeword received.\n";
    }

    closesocket(clientSocket);
    closesocket(serverSocket);
    WSACleanup();

    return 0;
}