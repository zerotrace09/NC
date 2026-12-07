
#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

#define PORT 5004

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&server, sizeof(server));
    listen(s, 1);

    cout << "Receiver waiting...\n";

    SOCKET client = accept(s, NULL, NULL);
    cout << "Sender connected!\n";

    string code;
    char ch;

    // Receive complete codeword until newline
    while (recv(client, &ch, 1, 0) > 0 && ch != '\n') {
        code += ch;
    }

    cout << "Received codeword: " << code << endl;

    bool valid = code.size() >= 5;

    for (char c : code) {
        if (c != '0' && c != '1')
            valid = false;
    }

    string a = code;
    string g = "10011";

    if (valid) {
        // CRC verification
        for (int i = 0; i + 4 < (int)a.size(); i++) {
            if (a[i] == '1') {
                for (int j = 0; j < 5; j++) {
                    a[i + j] = (a[i + j] == g[j]) ? '0' : '1';
                }
            }
        }

        string rem = a.substr(a.size() - 4);

        cout << "CRC remainder: " << rem << endl;

        string reply;

        if (rem == "0000") {
            cout << "No error detected!\n";
            reply = "No error detected!";
        } else {
            cout << "Error detected!\n";
            reply = "Error detected!";
        }

        send(client, reply.c_str(), (int)reply.size(), 0);
    } else {
        cout << "Invalid codeword received!\n";
        string reply = "Invalid codeword!";
        send(client, reply.c_str(), (int)reply.size(), 0);
    }

    closesocket(client);
    closesocket(s);
    WSACleanup();

    return 0;
}
