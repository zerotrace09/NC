
#include <iostream>
#include <fstream>
#include <string>
#include <winsock2.h>
using namespace std;

#define PORT 5011
#define BUFFER_SIZE 1024

bool sendAll(SOCKET s, const char* data, int size) {
    int total = 0;

    while (total < size) {
        int n = send(s, data + total, size - total, 0);

        if (n <= 0)
            return false;

        total += n;
    }

    return true;
}

bool receiveAll(SOCKET s, char* data, int size) {
    int total = 0;

    while (total < size) {
        int n = recv(s, data + total, size - total, 0);

        if (n <= 0)
            return false;

        total += n;
    }

    return true;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(clientSocket, (sockaddr*)&server,
                sizeof(server)) == SOCKET_ERROR) {
        cout << "Connection failed! Start server first.\n";
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    cout << "Connected to file server!\n";

    string filename;
    cout << "Enter file name: ";
    getline(cin, filename);

    ifstream input(filename, ios::binary | ios::ate);

    if (!input) {
        cout << "File not found!\n";
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    long long fileSize = input.tellg();
    input.seekg(0, ios::beg);

    // Send filename and file size
    string header = filename + " " +
                    to_string(fileSize) + "\n";

    if (!sendAll(clientSocket, header.c_str(),
                 (int)header.size())) {
        cout << "Header sending failed!\n";
        input.close();
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    cout << "File name: " << filename << endl;
    cout << "File size: " << fileSize << " bytes\n";

    char buffer[BUFFER_SIZE];
    long long remaining = fileSize;

    while (remaining > 0) {
        int chunk = (remaining > BUFFER_SIZE)
                    ? BUFFER_SIZE : (int)remaining;

        input.read(buffer, chunk);
        int bytesRead = (int)input.gcount();

        if (bytesRead != chunk ||
            !sendAll(clientSocket, buffer, bytesRead)) {
            cout << "File sending failed!\n";
            input.close();
            closesocket(clientSocket);
            WSACleanup();
            return 1;
        }

        remaining -= bytesRead;
    }

    input.close();

    cout << "File sent successfully!\n";

    char reply[1024] = {0};

    int bytes = recv(clientSocket, reply,
                     sizeof(reply) - 1, 0);

    if (bytes > 0) {
        reply[bytes] = '\0';
        cout << "Server response: " << reply << endl;
    }

    closesocket(clientSocket);
    WSACleanup();

    return 0;
}
