
#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
#include <winsock2.h>
using namespace std;

#define PORT 5013
#define BUFFER_SIZE 4096

bool receiveAll(SOCKET s, char* data, int size) {
    int total = 0;
    while (total < size) {
        int n = recv(s, data + total, size - total, 0);
        if (n <= 0) return false;
        total += n;
    }
    return true;
}

bool receiveLine(SOCKET s, string& line) {
    line.clear();
    char ch;

    while (true) {
        int n = recv(s, &ch, 1, 0);
        if (n <= 0) return false;
        if (ch == '\n') return true;
        line += ch;
        if (line.size() > 255) return false;
    }
}

bool sendAll(SOCKET s, const char* data, int size) {
    int total = 0;
    while (total < size) {
        int n = send(s, data + total, size - total, 0);
        if (n <= 0) return false;
        total += n;
    }
    return true;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    if (bind(serverSocket, (sockaddr*)&server,
             sizeof(server)) == SOCKET_ERROR) {
        cout << "Bind failed!\n";
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    listen(serverSocket, 1);
    cout << "Audio/Video Server waiting...\n";

    SOCKET client = accept(serverSocket, NULL, NULL);

    if (client == INVALID_SOCKET) {
        cout << "Connection failed!\n";
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    cout << "Client connected!\n";

    string header;

    if (!receiveLine(client, header)) {
        cout << "Header reception failed!\n";
        closesocket(client);
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    size_t pos = header.find(' ');
    if (pos == string::npos) {
        cout << "Invalid header!\n";
        closesocket(client);
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    string filename = header.substr(0, pos);
    long long fileSize;

    try {
        fileSize = stoll(header.substr(pos + 1));
    } catch (...) {
        cout << "Invalid file size!\n";
        closesocket(client);
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    for (char c : filename) {
        if (!isalnum((unsigned char)c) &&
            c != '.' && c != '_' && c != '-') {
            cout << "Invalid filename!\n";
            closesocket(client);
            closesocket(serverSocket);
            WSACleanup();
            return 1;
        }
    }

    if (filename.empty() || fileSize < 0 ||
        fileSize > 1000000000LL) {
        cout << "Invalid file information!\n";
        closesocket(client);
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    cout << "Receiving: " << filename << endl;
    cout << "File size: " << fileSize << " bytes\n";

    ofstream output("received_" + filename, ios::binary);

    if (!output) {
        cout << "Cannot create output file!\n";
        closesocket(client);
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    char buffer[BUFFER_SIZE];
    long long remaining = fileSize;

    while (remaining > 0) {
        int chunk = remaining > BUFFER_SIZE
                    ? BUFFER_SIZE : (int)remaining;

        if (!receiveAll(client, buffer, chunk)) {
            cout << "File reception failed!\n";
            output.close();
            closesocket(client);
            closesocket(serverSocket);
            WSACleanup();
            return 1;
        }

        output.write(buffer, chunk);

        if (!output) {
            cout << "File writing failed!\n";
            output.close();
            closesocket(client);
            closesocket(serverSocket);
            WSACleanup();
            return 1;
        }

        remaining -= chunk;
    }

    output.close();

    cout << "File received successfully!\n";
    cout << "Saved as: received_" << filename << endl;

    string response = "TRANSFER SUCCESSFUL";
    sendAll(client, response.c_str(), (int)response.size());

    closesocket(client);
    closesocket(serverSocket);
    WSACleanup();

    return 0;
}
