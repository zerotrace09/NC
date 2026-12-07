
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

int getAck(string msg) {
    int ack = -1;
    if (sscanf_s(msg.c_str(), "ACK %d", &ack) != 1)
        return -1;
    return ack;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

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

    for (int base = 1; base <= 6; base += WINDOW) {
        bool acked[4] = {false};

        cout << "\nSending window: ";

        for (int i = base; i < base + WINDOW; i++) {
            cout << i << " ";
        }
        cout << endl;

        // Send all frames in the window
        for (int i = base; i < base + WINDOW; i++) {
            cout << "Sending Frame " << i << endl;

            if (!sendLine(s, to_string(i) + ":DATA" + to_string(i))) {
                cout << "Send failed!\n";
                closesocket(s);
                WSACleanup();
                return 1;
            }
        }

        // First window: Frame 2 is deliberately lost
        int expectedAcks = (base == 1) ? 2 : 3;

        for (int i = 0; i < expectedAcks; i++) {
            string reply;

            if (!receiveLine(s, reply)) {
                cout << "ACK reception failed!\n";
                closesocket(s);
                WSACleanup();
                return 1;
            }

            int ack = getAck(reply);

            if (ack >= base && ack < base + WINDOW) {
                acked[ack - base] = true;
                cout << "ACK " << ack << " received!\n";
            }
        }

        // Retransmit only the missing frame
        for (int i = base; i < base + WINDOW; i++) {
            if (!acked[i - base]) {
                cout << "Retransmitting only Frame " << i << endl;

                sendLine(s, to_string(i) + ":DATA" + to_string(i));

                string reply;
                if (!receiveLine(s, reply)) {
                    cout << "ACK reception failed!\n";
                    closesocket(s);
                    WSACleanup();
                    return 1;
                }

                cout << reply << " received!\n";
            }
        }
    }

    cout << "\nAll frames transmitted successfully!\n";

    closesocket(s);
    WSACleanup();
    return 0;
}
