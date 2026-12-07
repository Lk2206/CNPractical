
#include <iostream>
#include <winsock2.h>
#include <windows.h>
#include <vector>
#include <string>

using namespace std;

vector<SOCKET> clients;
CRITICAL_SECTION cs;

void broadcast(string msg, SOCKET sender)
{
    EnterCriticalSection(&cs);

    for (int i = 0; i < clients.size(); i++)
    {
        if (clients[i] != sender)
        {
            send(clients[i], msg.c_str(), msg.length(), 0);
        }
    }

    LeaveCriticalSection(&cs);
}

DWORD WINAPI handleClient(LPVOID lp)
{
    SOCKET client = (SOCKET)lp;
    char buffer[1024];

    while (true)
    {
        int n = recv(client, buffer, sizeof(buffer), 0);

        if (n <= 0)
            break;

        string msg(buffer, n);

        cout << "Client: " << msg << endl;

        broadcast("Client: " + msg, client);
    }

    EnterCriticalSection(&cs);

    for (int i = 0; i < clients.size(); i++)
    {
        if (clients[i] == client)
        {
            clients.erase(clients.begin() + i);
            break;
        }
    }

    LeaveCriticalSection(&cs);

    closesocket(client);

    cout << "Client disconnected!" << endl;

    return 0;
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    InitializeCriticalSection(&cs);

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8084);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));

    listen(serverSocket, 5);

    cout << "Chat Server Started!" << endl;
    cout << "Waiting for clients..." << endl;

    while (true)
    {
        SOCKET clientSocket = accept(serverSocket, NULL, NULL);

        if (clientSocket == INVALID_SOCKET)
            continue;

        EnterCriticalSection(&cs);
        clients.push_back(clientSocket);
        LeaveCriticalSection(&cs);

        cout << "New client connected!" << endl;

        HANDLE hThread = CreateThread(
            NULL, 0, handleClient,
            (LPVOID)clientSocket, 0, NULL
        );

        if (hThread != NULL)
            CloseHandle(hThread);
        else
        {
            EnterCriticalSection(&cs);
            clients.pop_back();
            LeaveCriticalSection(&cs);
            closesocket(clientSocket);
        }
    }

    DeleteCriticalSection(&cs);
    closesocket(serverSocket);
    WSACleanup();

    return 0;
}