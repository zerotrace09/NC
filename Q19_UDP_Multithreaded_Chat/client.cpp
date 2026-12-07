
#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <thread>
#include <atomic>
#include <string>

using namespace std;

atomic<bool> running(true);

void receiveMessages(SOCKET clientSocket)
{
    char buffer[1024];

    while (running)
    {
        sockaddr_in sender{};
        int senderLength = sizeof(sender);

        int bytes = recvfrom(
            clientSocket, buffer, sizeof(buffer) - 1, 0,
            (sockaddr*)&sender, &senderLength
        );

        if (bytes == SOCKET_ERROR)
        {
            int error = WSAGetLastError();

            if (error == WSAETIMEDOUT)
                continue;

            if (running)
                cout << "Receive error: " << error << endl;
            break;
        }

        buffer[bytes] = '\0';
        string message(buffer);

        cout << "\nServer: " << message << endl;

        if (message == "exit")
        {
            running = false;
            break;
        }

        cout << "You: ";
        cout.flush();
    }
}

int main()
{
    WSADATA wsa;

    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
    {
        cout << "Winsock initialization failed." << endl;
        return 1;
    }

    SOCKET clientSocket = socket(AF_INET, SOCK_DGRAM, 0);

    if (clientSocket == INVALID_SOCKET)
    {
        cout << "Socket creation failed: "
             << WSAGetLastError() << endl;
        WSACleanup();
        return 1;
    }

    DWORD timeout = 500;
    setsockopt(clientSocket, SOL_SOCKET, SO_RCVTIMEO,
               (const char*)&timeout, sizeof(timeout));

    sockaddr_in serverAddress{};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(5019);

    string ip;
    cout << "Server IP: ";
    cin >> ip;
    cin.ignore();

    if (InetPtonA(AF_INET, ip.c_str(),
                  &serverAddress.sin_addr) != 1)
    {
        cout << "Invalid IP address." << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    // Register this client with the server
    const char* joinMessage = "JOIN";

    if (sendto(clientSocket, joinMessage, 4, 0,
               (sockaddr*)&serverAddress,
               sizeof(serverAddress)) == SOCKET_ERROR)
    {
        cout << "Registration failed." << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    cout << "UDP chat started!" << endl;

    thread receiver(receiveMessages, clientSocket);

    string message;

    while (running)
    {
        cout << "You: ";

        if (!getline(cin, message))
            break;

        if (!running)
            break;

        if (sendto(clientSocket, message.c_str(),
                   (int)message.size(), 0,
                   (sockaddr*)&serverAddress,
                   sizeof(serverAddress)) == SOCKET_ERROR)
        {
            cout << "Send failed: "
                 << WSAGetLastError() << endl;
            continue;
        }

        if (message == "exit")
        {
            running = false;
            break;
        }
    }

    running = false;
    closesocket(clientSocket);
    receiver.join();

    WSACleanup();

    cout << "Chat ended." << endl;
    return 0;
}
