
#include <iostream>
#include <string>
#include <sstream>
#include <winsock2.h>
using namespace std;

#define PORT 5005

bool sendLine(SOCKET s, string msg) {
    msg += "\n";
    return send(s, msg.c_str(), (int)msg.size(), 0) != SOCKET_ERROR;
}

bool receiveLine(SOCKET s, string &msg) {
    msg = "";
    char ch;

    while (true) {
        int n = recv(s, &ch, 1, 0);

        if (n <= 0)
            return false;

        if (ch == '\n')
            return true;

        msg += ch;
    }
}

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

    int expectedSeq = 0;
    string msg;

    while (receiveLine(client, msg)) {
        string type, data;
        int seq;

        stringstream ss(msg);
        ss >> type >> seq >> data;

        if (type != "DATA" || seq < 0 || seq > 1) {
            cout << "Invalid frame received!\n";
            continue;
        }

        cout << "Received " << data
             << " | Sequence: " << seq << endl;

        if (seq == expectedSeq) {
            cout << "New frame accepted.\n";

            expectedSeq = 1 - expectedSeq;

            int drop;
            cout << "Simulate ACK loss? (1=Yes, 0=No): ";
            cin >> drop;

            if (drop == 1) {
                cout << "ACK " << seq << " lost!\n\n";
                continue;
            }
        } else {
            cout << "Duplicate frame received.\n";
        }

        sendLine(client, "ACK " + to_string(seq));
        cout << "ACK " << seq << " sent.\n\n";
    }

    closesocket(client);
    closesocket(s);
    WSACleanup();

    return 0;
}
