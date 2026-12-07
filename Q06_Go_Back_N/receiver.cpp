
#include <iostream>
#include <string>
#include <sstream>
#include <winsock2.h>
using namespace std;

#define PORT 5006
#define WINDOW 3

bool sendLine(SOCKET s, string msg) {
    msg += "\n";
    int sent = 0;

    while (sent < (int)msg.size()) {
        int n = send(s, msg.c_str() + sent,
                     (int)msg.size() - sent, 0);
        if (n <= 0) return false;
        sent += n;
    }
    return true;
}

bool receiveLine(SOCKET s, string &msg) {
    msg = "";
    char ch;

    while (true) {
        int n = recv(s, &ch, 1, 0);
        if (n <= 0) return false;
        if (ch == '\n') return true;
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

    int expected = 1;
    bool frame2Dropped = false;

    while (expected <= 6) {
        string msg;

        // Receive one complete window
        for (int i = 0; i < WINDOW; i++) {
            if (!receiveLine(client, msg)) {
                cout << "Connection closed.\n";
                closesocket(client);
                closesocket(s);
                WSACleanup();
                return 1;
            }

            int seq = 0;
            string data;
            size_t colon = msg.find(':');

            if (colon == string::npos) {
                cout << "Invalid frame!\n";
                continue;
            }

            seq = stoi(msg.substr(0, colon));
            data = msg.substr(colon + 1);

            cout << "Received Frame " << seq
                 << " (" << data << ")\n";

            // Simulate loss of Frame 2 once
            if (seq == 2 && !frame2Dropped) {
                cout << "Frame 2 lost!\n";
                frame2Dropped = true;
            }
            else if (seq == expected) {
                cout << "Frame accepted.\n";
                expected++;
            }
            else if (seq < expected) {
                cout << "Duplicate frame ignored.\n";
            }
            else {
                cout << "Out-of-order frame rejected.\n";
            }
        }

        int ack = expected - 1;
        cout << "Sending cumulative ACK: " << ack << "\n\n";

        if (!sendLine(client, "ACK " + to_string(ack))) {
            cout << "ACK sending failed!\n";
            break;
        }
    }

    cout << "All frames received successfully!\n";

    closesocket(client);
    closesocket(s);
    WSACleanup();
    return 0;
}
