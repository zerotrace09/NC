
#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <thread>
#include <atomic>
#include <mutex>
#include <string>

using namespace std;

atomic<bool> running(true);
mutex peerMutex;

sockaddr_in clientAddress{};
bool clientRegistered = false;

void receiveMessages(SOCKET serverSocket)
{
    char buffer[1024];

    while (running)
    {
        sockaddr_in sender{};
        int senderLength = sizeof(sender);

        int bytes = recvfrom(
            serverSocket, buffer, sizeof(buffer) - 1, 0,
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

        {
            lock_guard<mutex> lock(peerMutex);
            clientAddress = sender;
            clientRegistered = true;
        }

        if (message == "JOIN")
        {
            cout << "Client registered!" << endl;
            continue;
        }

        cout << "\nClient: " << message << endl;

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

    SOCKET serverSocket = socket(AF_INET, SOCK_DGRAM, 0);

    if (serverSocket == INVALID_SOCKET)
    {
        cout << "Socket creation failed: "
             << WSAGetLastError() << endl;
        WSACleanup();
        return 1;
    }

    DWORD timeout = 500;
    setsockopt(serverSocket, SOL_SOCKET, SO_RCVTIMEO,
               (const char*)&timeout, sizeof(timeout));

    sockaddr_in serverAddress{};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(5019);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    if (bind(serverSocket, (sockaddr*)&serverAddress,
             sizeof(serverAddress)) == SOCKET_ERROR)
    {
        cout << "Bind failed: " << WSAGetLastError() << endl;
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    cout << "UDP Chat Server started on port 5019." << endl;
    cout << "Waiting for client..." << endl;

    thread receiver(receiveMessages, serverSocket);

    string message;

    while (running)
    {
        cout << "You: ";

        if (!getline(cin, message))
            break;

        if (!running)
            break;

        sockaddr_in destination{};
        bool ready = false;

        {
            lock_guard<mutex> lock(peerMutex);

            if (clientRegistered)
            {
                destination = clientAddress;
                ready = true;
            }
        }

        if (!ready)
        {
            cout << "Waiting for client registration. "
                 << "Start the client first." << endl;
            continue;
        }

        if (sendto(serverSocket, message.c_str(),
                   (int)message.size(), 0,
                   (sockaddr*)&destination,
                   sizeof(destination)) == SOCKET_ERROR)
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
    closesocket(serverSocket);
    receiver.join();

    WSACleanup();

    cout << "Chat ended." << endl;
    return 0;
}
