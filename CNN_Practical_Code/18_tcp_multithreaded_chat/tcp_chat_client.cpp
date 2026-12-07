
#include <iostream>
#include <winsock2.h>
#include <windows.h>
#include <string>

using namespace std;

SOCKET clientSocket;
volatile LONG running = 1;

DWORD WINAPI receiveMessages(LPVOID lp)
{
    char buffer[1024];

    while (InterlockedCompareExchange(&running, 1, 1))
    {
        int n = recv(clientSocket, buffer, sizeof(buffer), 0);

        if (n <= 0)
        {
            InterlockedExchange(&running, 0);
            break;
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

    clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8084);

    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(clientSocket, (sockaddr*)&serverAddr,
                sizeof(serverAddr)) == SOCKET_ERROR)
    {
        cout << "Connection failed!" << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    cout << "Connected to Chat Server!" << endl;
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

        message += "\n";

        int sent = 0;

        while (sent < message.length())
        {
            int n = send(clientSocket,
                         message.c_str() + sent,
                         message.length() - sent, 0);

            if (n <= 0)
            {
                InterlockedExchange(&running, 0);
                break;
            }

            sent += n;
        }
    }

    InterlockedExchange(&running, 0);

    shutdown(clientSocket, SD_BOTH);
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