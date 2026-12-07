
#include <iostream>
#include <string>
#include <sstream>
#include <winsock2.h>
using namespace std;

#define PORT 5012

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
    msg.clear();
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

    SOCKET clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(clientSocket, (sockaddr*)&server,
                sizeof(server)) == SOCKET_ERROR) {
        cout << "Connection failed! Start server first.\n";
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    cout << "Connected to TCP Calculator Server!\n";

    int choice;

    while (true) {
        cout << "\n===== TCP CALCULATOR =====\n";
        cout << "1. Addition\n";
        cout << "2. Subtraction\n";
        cout << "3. Multiplication\n";
        cout << "4. Division\n";
        cout << "5. Sin\n";
        cout << "6. Cos\n";
        cout << "7. Tan\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";

        if (!(cin >> choice)) break;

        if (choice == 0) {
            sendLine(clientSocket, "EXIT");
            cout << "Disconnected from server.\n";
            break;
        }

        string operation;
        double a, b;

        switch (choice) {
            case 1: operation = "ADD"; break;
            case 2: operation = "SUB"; break;
            case 3: operation = "MUL"; break;
            case 4: operation = "DIV"; break;
            case 5: operation = "SIN"; break;
            case 6: operation = "COS"; break;
            case 7: operation = "TAN"; break;
            default:
                cout << "Invalid choice!\n";
                continue;
        }

        string request;

        if (choice >= 1 && choice <= 4) {
            cout << "Enter two numbers: ";
            if (!(cin >> a >> b)) break;

            request = operation + " " +
                      to_string(a) + " " + to_string(b);
        }
        else {
            cout << "Enter angle in degrees: ";
            if (!(cin >> a)) break;

            request = operation + " " + to_string(a);
        }

        if (!sendLine(clientSocket, request)) {
            cout << "Request sending failed!\n";
            break;
        }

        string response;

        if (!receiveLine(clientSocket, response)) {
            cout << "Server disconnected!\n";
            break;
        }

        cout << "Server Response: " << response << endl;
    }

    closesocket(clientSocket);
    WSACleanup();

    return 0;
}
