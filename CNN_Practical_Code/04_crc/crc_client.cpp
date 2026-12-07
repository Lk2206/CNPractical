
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

// Function to generate CRC codeword
string generateCRC(string data) {

    string appendedData = data + string(generator.length() - 1, '0');

    string remainder = divideCRC(appendedData, generator);

    return data + remainder;
}

// Function to validate binary input
bool validData(string data) {

    if (data.empty())
        return false;

    for (char bit : data) {
        if (bit != '0' && bit != '1')
            return false;
    }

    return true;
}

int main() {

    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(clientSocket, (sockaddr*)&server,
                sizeof(server)) == SOCKET_ERROR) {
        cout << "Connection failed.";
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    string data;

    cout << "Enter binary data: ";
    cin >> data;

    if (!validData(data)) {
        cout << "Invalid binary data.";
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    string codeword = generateCRC(data);

    cout << "\nGenerated CRC Codeword: " << codeword;

    int position;

    cout << "\nEnter error position (0 for no error): ";
    cin >> position;

    if (position < 0 || position > codeword.length()) {
        cout << "Invalid position.";
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    // Introduce an error if requested
    if (position != 0) {
        codeword[position - 1] =
            (codeword[position - 1] == '0') ? '1' : '0';
    }

    cout << "\nTransmitted Codeword: " << codeword;

    // Send codeword followed by newline
    string message = codeword + "\n";

    send(clientSocket, message.c_str(),
         message.length(), 0);

    cout << "\nData sent successfully.\n";

    closesocket(clientSocket);
    WSACleanup();

    return 0;
}