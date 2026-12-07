
#include <iostream>
#include <fstream>
#include <string>
#include <winsock2.h>
#include <cstdint>
#include <cstring>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

#define PORT 5003
#define DATA_SIZE 1000

#pragma pack(push, 1)
struct Packet
{
    uint32_t type;          // 1 = START, 2 = DATA, 3 = END
    uint32_t sequence;
    uint64_t fileSize;
    char filename[256];
    uint32_t dataSize;
    char data[DATA_SIZE];
};
#pragma pack(pop)

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET receiverSocket = socket(AF_INET, SOCK_DGRAM, 0);

    if (receiverSocket == INVALID_SOCKET)
    {
        cout << "Socket creation failed!" << endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in receiverAddr{};
    receiverAddr.sin_family = AF_INET;
    receiverAddr.sin_port = htons(PORT);
    receiverAddr.sin_addr.s_addr = INADDR_ANY;

    if (bind(receiverSocket, (sockaddr*)&receiverAddr,
             sizeof(receiverAddr)) == SOCKET_ERROR)
    {
        cout << "Bind failed!" << endl;
        closesocket(receiverSocket);
        WSACleanup();
        return 1;
    }

    cout << "UDP Receiver waiting on port " << PORT << "..." << endl;

    sockaddr_in senderAddr{};
    int senderLen = sizeof(senderAddr);

    Packet packet{};

    int n = recvfrom(receiverSocket, (char*)&packet,
                     sizeof(packet), 0,
                     (sockaddr*)&senderAddr, &senderLen);

    if (n != sizeof(packet) || packet.type != 1)
    {
        cout << "Invalid start packet!" << endl;
        closesocket(receiverSocket);
        WSACleanup();
        return 1;
    }

    string filename(packet.filename);
    uint64_t fileSize = packet.fileSize;

    if (filename.empty() || filename.find_first_of("/\\:") != string::npos ||
        fileSize > 1073741824ULL)
    {
        cout << "Invalid filename or file size!" << endl;
        closesocket(receiverSocket);
        WSACleanup();
        return 1;
    }

    ofstream outputFile("received_" + filename, ios::binary);

    if (!outputFile)
    {
        cout << "Could not create output file!" << endl;
        closesocket(receiverSocket);
        WSACleanup();
        return 1;
    }

    cout << "Receiving file: " << filename << endl;

    uint64_t received = 0;

    while (true)
    {
        memset(&packet, 0, sizeof(packet));

        n = recvfrom(receiverSocket, (char*)&packet,
                     sizeof(packet), 0,
                     (sockaddr*)&senderAddr, &senderLen);

        if (n != sizeof(packet))
        {
            cout << "Invalid or incomplete packet!" << endl;
            break;
        }

        if (packet.type == 3)
        {
            break;
        }

        if (packet.type == 2)
        {
            if (packet.dataSize > DATA_SIZE ||
                received + packet.dataSize > fileSize)
            {
                cout << "Invalid data packet!" << endl;
                break;
            }

            outputFile.write(packet.data, packet.dataSize);
            received += packet.dataSize;
        }
    }

    outputFile.close();

    if (received == fileSize)
    {
        cout << "File received successfully!" << endl;
        cout << "Saved as: received_" << filename << endl;
    }
    else
    {
        cout << "Transfer incomplete. Received "
             << received << " of " << fileSize << " bytes." << endl;
    }

    closesocket(receiverSocket);
    WSACleanup();

    return 0;
}
