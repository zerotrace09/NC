
#include <iostream>
#include <winsock2.h>
using namespace std;

#define PORT 5003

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

    char code[8] = {0};

    int n = recv(client, code, 7, MSG_WAITALL);

    if (n != 7) {
        cout << "Data reception failed!\n";
        closesocket(client);
        closesocket(s);
        WSACleanup();
        return 1;
    }

    int c[8] = {0};

    cout << "Received code: " << code << endl;

    for (int i = 1; i <= 7; i++) {
        if (code[i - 1] != '0' && code[i - 1] != '1') {
            cout << "Invalid data received!\n";
            closesocket(client);
            closesocket(s);
            WSACleanup();
            return 1;
        }
        c[i] = code[i - 1] - '0';
    }

    int pos;
    cout << "Enter error position (0-7): ";
    cin >> pos;

    if (pos < 0 || pos > 7) {
        cout << "Invalid position!\n";
    } else {
        // Simulate error
        if (pos != 0)
            c[pos] = c[pos] ^ 1;

        // Calculate syndrome
        int p1 = c[1] ^ c[3] ^ c[5] ^ c[7];
        int p2 = c[2] ^ c[3] ^ c[6] ^ c[7];
        int p4 = c[4] ^ c[5] ^ c[6] ^ c[7];

        int error = p1 + 2 * p2 + 4 * p4;

        cout << "Syndrome: " << error << endl;

        if (error != 0) {
            cout << "Error at position: " << error << endl;
            c[error] = c[error] ^ 1;
            cout << "Error corrected!\n";
        } else {
            cout << "No error detected!\n";
        }

        char corrected[8];

        for (int i = 1; i <= 7; i++)
            corrected[i - 1] = c[i] + '0';

        corrected[7] = '\0';

        cout << "Corrected code: " << corrected << endl;

        // Send corrected code back
        send(client, corrected, 7, 0);
    }

    closesocket(client);
    closesocket(s);
    WSACleanup();

    return 0;
}
