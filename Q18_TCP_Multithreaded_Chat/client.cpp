
#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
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

            cout << "\nServer: " << message << endl;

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

    SOCKET clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(5018);

    string ip;
    cout << "Server IP: ";
    cin >> ip;
    cin.ignore();

    if (InetPtonA(AF_INET, ip.c_str(),
                  &address.sin_addr) != 1)
    {
        cout << "Invalid IP address." << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    if (connect(clientSocket, (sockaddr*)&address,
                sizeof(address)) == SOCKET_ERROR)
    {
        cout << "Connection failed: "
             << WSAGetLastError() << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    cout << "Connected to chat server!" << endl;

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
    WSACleanup();

    cout << "Chat ended." << endl;
    return 0;
}
