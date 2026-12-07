
#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

#define PORT 5007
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

int getSequence(string msg) {
    size_t p = msg.find(':');
    if (p == string::npos) return -1;

    try {
        return stoi(msg.substr(0, p));
    } catch (...) {
        return -1;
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

    if (bind(s, (sockaddr*)&server, sizeof(server)) == SOCKET_ERROR) {
        cout << "Bind failed!\n";
        closesocket(s);
        WSACleanup();
        return 1;
    }

    listen(s, 1);
    cout << "Receiver waiting...\n";

    SOCKET client = accept(s, NULL, NULL);
    cout << "Sender connected!\n";

    bool frame2Dropped = false;

    // Process two windows of three frames each
    for (int batch = 0; batch < 2; batch++) {

        cout << "\nReceiving window " << batch + 1 << endl;

        for (int i = 0; i < WINDOW; i++) {
            string msg;

            if (!receiveLine(client, msg)) {
                cout << "Connection closed.\n";
                closesocket(client);
                closesocket(s);
                WSACleanup();
                return 1;
            }

            int seq = getSequence(msg);

            if (seq < 1 || seq > 6) {
                cout << "Invalid frame!\n";
                continue;
            }

            cout << "Received Frame " << seq << endl;

            // Simulate loss of Frame 2 only once
            if (seq == 2 && !frame2Dropped) {
                cout << "Frame 2 lost! No ACK sent.\n";
                frame2Dropped = true;
            } else {
                cout << "Frame " << seq << " accepted and buffered.\n";
                sendLine(client, "ACK " + to_string(seq));
                cout << "ACK " << seq << " sent.\n";
            }
        }

        // Wait for the retransmission of Frame 2
        if (batch == 0) {
            string msg;

            if (!receiveLine(client, msg)) {
                cout << "Retransmission not received.\n";
                break;
            }

            int seq = getSequence(msg);

            cout << "\nReceived retransmitted Frame " << seq << endl;

            if (seq == 2) {
                cout << "Frame 2 accepted.\n";
                sendLine(client, "ACK 2");
                cout << "ACK 2 sent.\n";
            }
        }
    }

    cout << "\nAll frames received successfully!\n";

    closesocket(client);
    closesocket(s);
    WSACleanup();
    return 0;
}
