
#include <iostream>
#include <winsock2.h>
using namespace std;

#define PORT 5003

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    int c[8] = {0}, d[4];

    cout << "Enter 4 data bits: ";
    for (int i = 0; i < 4; i++) {
        cin >> d[i];

        if (d[i] != 0 && d[i] != 1) {
            cout << "Invalid input!\n";
            WSACleanup();
            return 1;
        }
    }

    // Place data bits
    c[3] = d[0];
    c[5] = d[1];
    c[6] = d[2];
    c[7] = d[3];

    // Calculate parity bits
    c[1] = c[3] ^ c[5] ^ c[7];
    c[2] = c[3] ^ c[6] ^ c[7];
    c[4] = c[5] ^ c[6] ^ c[7];

    char code[8];

    for (int i = 1; i <= 7; i++)
        code[i - 1] = c[i] + '0';

    code[7] = '\0';

    cout << "Hamming Code: " << code << endl;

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

    send(s, code, 7, 0);
    cout << "Hamming code sent successfully!\n";

    char reply[8] = {0};
    int n = recv(s, reply, 7, MSG_WAITALL);

    if (n == 7)
        cout << "Corrected code received: " << reply << endl;
    else
        cout << "No corrected code received.\n";

    closesocket(s);
    WSACleanup();

    return 0;
}
