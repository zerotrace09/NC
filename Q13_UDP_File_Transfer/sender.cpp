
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

bool sendPacket(SOCKET sock, Packet &packet,
                sockaddr_in &serverAddr)
{
    int n = sendto(sock, (char*)&packet, sizeof(packet), 0,
                   (sockaddr*)&serverAddr, sizeof(serverAddr));

    return n == sizeof(packet);
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET senderSocket = socket(AF_INET, SOCK_DGRAM, 0);

    if (senderSocket == INVALID_SOCKET)
    {
        cout << "Socket creation failed!" << endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    string filename;

    cout << "Enter filename to send: ";
    cin >> filename;

    if (filename.empty() ||
        filename.find_first_of("/\\:") != string::npos)
    {
        cout << "Enter a simple filename without a path." << endl;
        closesocket(senderSocket);
        WSACleanup();
        return 1;
    }

    ifstream inputFile(filename, ios::binary | ios::ate);

    if (!inputFile)
    {
        cout << "File not found!" << endl;
        closesocket(senderSocket);
        WSACleanup();
        return 1;
    }

    uint64_t fileSize = (uint64_t)inputFile.tellg();
    inputFile.seekg(0, ios::beg);

    Packet packet{};

    // Send START packet
    packet.type = 1;
    packet.fileSize = fileSize;
    strncpy(packet.filename, filename.c_str(),
        sizeof(packet.filename) - 1);

    if (!sendPacket(senderSocket, packet, serverAddr))
    {
        cout << "Failed to send file information!" << endl;
        inputFile.close();
        closesocket(senderSocket);
        WSACleanup();
        return 1;
    }

    cout << "Sending file: " << filename << endl;

    uint32_t sequence = 0;

    // Send file data
    while (inputFile)
    {
        memset(&packet, 0, sizeof(packet));

        inputFile.read(packet.data, DATA_SIZE);
        int bytesRead = (int)inputFile.gcount();

        if (bytesRead <= 0)
            break;

        packet.type = 2;
        packet.sequence = sequence++;
        packet.dataSize = bytesRead;

        if (!sendPacket(senderSocket, packet, serverAddr))
        {
            cout << "Failed to send data packet!" << endl;
            inputFile.close();
            closesocket(senderSocket);
            WSACleanup();
            return 1;
        }
    }

    // Send END packet
    memset(&packet, 0, sizeof(packet));
    packet.type = 3;

    if (!sendPacket(senderSocket, packet, serverAddr))
    {
        cout << "Failed to send end packet!" << endl;
        inputFile.close();
        closesocket(senderSocket);
        WSACleanup();
        return 1;
    }

    inputFile.close();

    cout << "File sent successfully!" << endl;
    cout << "Total data packets sent: " << sequence << endl;

    closesocket(senderSocket);
    WSACleanup();

    return 0;
}
