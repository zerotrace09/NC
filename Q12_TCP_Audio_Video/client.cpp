
#include <iostream>
#include <fstream>
#include <string>
#include <winsock2.h>
using namespace std;

#define PORT 5013
#define BUFFER_SIZE 4096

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

    SOCKET client = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(client, (sockaddr*)&server,
                sizeof(server)) == SOCKET_ERROR) {
        cout << "Connection failed! Start server first.\n";
        closesocket(client);
        WSACleanup();
        return 1;
    }

    cout << "Connected to Audio/Video Server!\n";

    string filename;
    cout << "Enter audio/video filename: ";
    getline(cin, filename);

    if (filename.empty() || filename.find(' ') != string::npos ||
        filename.find('/') != string::npos ||
        filename.find('\\') != string::npos) {
        cout << "Enter a simple filename without spaces or paths.\n";
        closesocket(client);
        WSACleanup();
        return 1;
    }

    ifstream input(filename, ios::binary | ios::ate);

    if (!input) {
        cout << "File not found!\n";
        closesocket(client);
        WSACleanup();
        return 1;
    }

    long long fileSize = input.tellg();
    input.seekg(0, ios::beg);

    string header = filename + " " +
                    to_string(fileSize) + "\n";

    if (!sendAll(client, header.c_str(), (int)header.size())) {
        cout << "Header sending failed!\n";
        input.close();
        closesocket(client);
        WSACleanup();
        return 1;
    }

    cout << "File size: " << fileSize << " bytes\n";

    char buffer[BUFFER_SIZE];
    long long remaining = fileSize;

    while (remaining > 0) {
        int chunk = remaining > BUFFER_SIZE
                    ? BUFFER_SIZE : (int)remaining;

        input.read(buffer, chunk);
        int bytesRead = (int)input.gcount();

        if (bytesRead != chunk ||
            !sendAll(client, buffer, bytesRead)) {
            cout << "File transfer failed!\n";
            input.close();
            closesocket(client);
            WSACleanup();
            return 1;
        }

        remaining -= bytesRead;
    }

    input.close();

    cout << "Audio/Video file sent successfully!\n";

    char response[100] = {0};
    int bytes = recv(client, response, sizeof(response) - 1, 0);

    if (bytes > 0) {
        response[bytes] = '\0';
        cout << "Server response: " << response << endl;
    }

    closesocket(client);
    WSACleanup();

    return 0;
}
