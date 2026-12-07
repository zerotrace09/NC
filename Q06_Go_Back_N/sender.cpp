
#include <iostream>
#include <string>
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
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(s, (sockaddr*)&server, sizeof(server)) == SOCKET_ERROR) {
        cout << "Connection failed! Start receiver first.\n";
        closesocket(s);
        WSACleanup();
        return 1;
    }

    int totalFrames = 6;
    int base = 1;

    while (base <= totalFrames) {
        int end = min(base + WINDOW - 1, totalFrames);

        cout << "\nSending window: ";
        for (int i = base; i <= end; i++) {
            cout << i << " ";
        }
        cout << endl;

        // Send all frames in the current window
        for (int i = base; i <= end; i++) {
            cout << "Sending Frame " << i << endl;
            if (!sendLine(s, to_string(i) + ":DATA" + to_string(i))) {
                cout << "Sending failed!\n";
                closesocket(s);
                WSACleanup();
                return 1;
            }
        }

        string reply;
        if (!receiveLine(s, reply)) {
            cout << "ACK not received!\n";
            break;
        }

        int ack = -1;
        if (sscanf_s(reply.c_str(), "ACK %d", &ack) != 1) {
            cout << "Invalid ACK received!\n";
            break;
        }

        cout << "Cumulative ACK received: " << ack << endl;

        if (ack >= end) {
            base = end + 1;
        } else {
            cout << "Go-Back-N: Retransmitting the window.\n";
        }
    }

    if (base > totalFrames)
        cout << "\nAll frames sent successfully!\n";

    closesocket(s);
    WSACleanup();
    return 0;
}
