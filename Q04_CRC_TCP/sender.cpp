
#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

#define PORT 5004

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    string data;
    cout << "Enter binary data: ";
    cin >> data;

    for (char c : data) {
        if (c != '0' && c != '1') {
            cout << "Invalid input!\n";
            WSACleanup();
            return 1;
        }
    }

    // CRC generator: 10011
    string a = data + "0000";
    string g = "10011";

    for (int i = 0; i + 4 < (int)a.size(); i++) {
        if (a[i] == '1') {
            for (int j = 0; j < 5; j++) {
                a[i + j] = (a[i + j] == g[j]) ? '0' : '1';
            }
        }
    }

    string crc = a.substr(a.size() - 4);
    string code = data + crc;

    cout << "CRC: " << crc << endl;
    cout << "Transmitted codeword: " << code << endl;

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(s, (sockaddr*)&server, sizeof(server)) == SOCKET_ERROR) {
        cout << "Connection failed! Start receiver first.\n";
        closesocket(s);
        WSACleanup();
        return 1;
    }

    code += "\n";
    send(s, code.c_str(), (int)code.size(), 0);

    cout << "Codeword sent successfully!\n";

    char reply[100] = {0};
    int n = recv(s, reply, sizeof(reply) - 1, 0);

    if (n > 0)
        cout << "Receiver: " << reply;

    closesocket(s);
    WSACleanup();

    return 0;
}
