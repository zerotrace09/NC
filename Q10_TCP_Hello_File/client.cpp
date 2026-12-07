
#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

#define PORT 5010

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(clientSocket, (sockaddr*)&server, sizeof(server)) == SOCKET_ERROR) {
        cout << "Connection failed! Start server first.\n";
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    cout << "Connected to server!\n";

    string message;
    cout << "Enter your message: ";
    getline(cin, message);

    send(clientSocket, message.c_str(), (int)message.size(), 0);
    cout << "Message sent successfully!\n";

    char buffer[1024] = {0};
    int bytes = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);

    if (bytes > 0) {
        buffer[bytes] = '\0';
        cout << "Reply from server: " << buffer << endl;
    }

    closesocket(clientSocket);
    WSACleanup();

    return 0;
}
