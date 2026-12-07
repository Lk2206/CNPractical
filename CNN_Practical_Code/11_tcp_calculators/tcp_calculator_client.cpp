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
    serverAddr.sin_port = htons(8081);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(clientSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));

    int choice;
    double a, b = 0, result;

    cout << "\n1. Addition";
    cout << "\n2. Subtraction";
    cout << "\n3. Multiplication";
    cout << "\n4. Division";
    cout << "\n5. Sine";
    cout << "\n6. Cosine";
    cout << "\n7. Tangent";

    cout << "\nEnter your choice: ";
    cin >> choice;

    if (choice < 1 || choice > 7) {
        cout << "Invalid choice!" << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 0;
    }

    cout << "Enter first number/angle: ";
    cin >> a;

    if (choice >= 1 && choice <= 4) {
        cout << "Enter second number: ";
        cin >> b;
    }

    send(clientSocket, (char*)&choice, sizeof(choice), 0);
    send(clientSocket, (char*)&a, sizeof(a), 0);

    if (choice >= 1 && choice <= 4) {
        send(clientSocket, (char*)&b, sizeof(b), 0);
    }

    recv(clientSocket, (char*)&result, sizeof(result), 0);

    if (choice == 4 && b == 0) {
        cout << "Cannot divide by zero!" << endl;
    } else if (choice == 7 && ((int)a % 180 == 90)) {
        cout << "Tangent is undefined for this angle." << endl;
    } else {
        cout << "Result = " << result << endl;
    }

    closesocket(clientSocket);
    WSACleanup();

    return 0;
}