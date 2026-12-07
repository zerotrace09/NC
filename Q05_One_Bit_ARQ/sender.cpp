
#include <iostream>
#include <string>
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
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(s, (sockaddr*)&server, sizeof(server)) == SOCKET_ERROR) {
        cout << "Connection failed! Start receiver first.\n";
        closesocket(s);
        WSACleanup();
        return 1;
    }

    // Wait up to 3 seconds for ACK
    DWORD timeout = 3000;
    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO,
               (char*)&timeout, sizeof(timeout));

    string frames[] = {"Frame1", "Frame2"};

    for (int i = 0; i < 2; i++) {
        int seq = i % 2;
        bool acknowledged = false;

        while (!acknowledged) {
            cout << "Sending " << frames[i]
                 << " | Sequence: " << seq << endl;

            sendLine(s, "DATA " + to_string(seq) + " " + frames[i]);

            string reply;

            if (!receiveLine(s, reply)) {
                cout << "ACK timeout! Retransmitting...\n";
                continue;
            }

            if (reply == "ACK " + to_string(seq)) {
                cout << "ACK " << seq << " received!\n\n";
                acknowledged = true;
            }
        }
    }

    cout << "All frames transmitted successfully!\n";

    closesocket(s);
    WSACleanup();
    return 0;
}
