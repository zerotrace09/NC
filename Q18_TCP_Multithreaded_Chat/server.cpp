
#include <iostream>
#include <winsock2.h>
#include <thread>
#include <atomic>
#include <string>

using namespace std;

atomic<bool> running(true);

void receiveMessages(SOCKET sock)
{
    char buffer[1024];
    string pending;

    while (running)
    {
        int n = recv(sock, buffer, sizeof(buffer), 0);

        if (n <= 0)
        {
            running = false;
            break;
        }

        pending.append(buffer, n);

        size_t pos;
        while ((pos = pending.find('\n')) != string::npos)
        {
            string message = pending.substr(0, pos);
            pending.erase(0, pos + 1);

            cout << "\nClient: " << message << endl;

            if (message == "exit")
            {
                running = false;
                return;
            }

            cout << "You: ";
            cout.flush();
        }
    }
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(5018);
    address.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (sockaddr*)&address, sizeof(address));
    listen(serverSocket, 1);

    cout << "Server waiting for client..." << endl;

    SOCKET clientSocket = accept(serverSocket, nullptr, nullptr);

    if (clientSocket == INVALID_SOCKET)
    {
        cout << "Client connection failed: "
             << WSAGetLastError() << endl;
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    cout << "Client connected!" << endl;

    thread receiver(receiveMessages, clientSocket);

    string message;

    while (running)
    {
        cout << "You: ";

        if (!getline(cin, message))
            break;

        string data = message + "\n";

        if (send(clientSocket, data.c_str(),
                 (int)data.size(), 0) == SOCKET_ERROR)
            break;

        if (message == "exit")
            break;
    }

    running = false;
    shutdown(clientSocket, SD_BOTH);
    receiver.join();

    closesocket(clientSocket);
    closesocket(serverSocket);
    WSACleanup();

    cout << "Chat ended." << endl;
    return 0;
}
