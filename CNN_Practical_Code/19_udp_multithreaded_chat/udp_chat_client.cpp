
#include <iostream>
#include <winsock2.h>
#include <windows.h>
#include <string>

using namespace std;

SOCKET clientSocket;
sockaddr_in serverAddr;
volatile LONG running = 1;

DWORD WINAPI receiveMessages(LPVOID lp)
{
    char buffer[1024];

    while (InterlockedCompareExchange(&running, 1, 1))
    {
        sockaddr_in from;
        int len = sizeof(from);

        int n = recvfrom(clientSocket, buffer, sizeof(buffer),
                         0, (sockaddr*)&from, &len);

        if (n == SOCKET_ERROR)
        {
            if (!InterlockedCompareExchange(&running, 1, 1))
                break;

            continue;
        }

        cout << "\n" << string(buffer, n) << endl;
        cout << "> " << flush;
    }

    return 0;
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    clientSocket = socket(AF_INET, SOCK_DGRAM, 0);

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8085);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    cout << "Connected to UDP Chat Server!" << endl;
    cout << "Type exit to quit." << endl;

    HANDLE hThread = CreateThread(
        NULL, 0, receiveMessages, NULL, 0, NULL
    );

    string message;

    while (InterlockedCompareExchange(&running, 1, 1))
    {
        cout << "> ";

        if (!getline(cin, message))
            break;

        if (message == "exit")
            break;

        int n = sendto(clientSocket, message.c_str(),
                       message.length(), 0,
                       (sockaddr*)&serverAddr,
                       sizeof(serverAddr));

        if (n == SOCKET_ERROR)
        {
            cout << "Message sending failed!" << endl;
            break;
        }
    }

    InterlockedExchange(&running, 0);

    closesocket(clientSocket);

    if (hThread != NULL)
    {
        WaitForSingleObject(hThread, INFINITE);
        CloseHandle(hThread);
    }

    WSACleanup();

    cout << "Disconnected from chat." << endl;

    return 0;
}