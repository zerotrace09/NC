
#include <iostream>
#include <string>
#include <sstream>
#include <cmath>
#include <winsock2.h>
using namespace std;

#define PORT 5012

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

string calculate(string request) {
    stringstream ss(request);
    string operation;
    double a, b;

    ss >> operation;

    if (operation == "ADD" || operation == "SUB" ||
        operation == "MUL" || operation == "DIV") {

        if (!(ss >> a >> b))
            return "ERROR Invalid numbers";

        double result;

        if (operation == "ADD")
            result = a + b;
        else if (operation == "SUB")
            result = a - b;
        else if (operation == "MUL")
            result = a * b;
        else {
            if (b == 0)
                return "ERROR Division by zero";

            result = a / b;
        }

        return "RESULT " + to_string(result);
    }

    if (operation == "SIN" || operation == "COS" ||
        operation == "TAN") {

        if (!(ss >> a))
            return "ERROR Invalid angle";

        // Convert degrees into radians
        double radians = a * 3.141592653589793 / 180.0;
        double result;

        if (operation == "SIN")
            result = sin(radians);
        else if (operation == "COS")
            result = cos(radians);
        else {
            if (fabs(cos(radians)) < 1e-10)
                return "ERROR Tan is undefined at this angle";

            result = tan(radians);
        }

        return "RESULT " + to_string(result);
    }

    return "ERROR Invalid operation";
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    if (bind(serverSocket, (sockaddr*)&server,
             sizeof(server)) == SOCKET_ERROR) {
        cout << "Bind failed!\n";
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    listen(serverSocket, 1);
    cout << "TCP Calculator Server waiting...\n";

    SOCKET client = accept(serverSocket, NULL, NULL);

    if (client == INVALID_SOCKET) {
        cout << "Client connection failed!\n";
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    cout << "Client connected!\n";

    string request;

    while (receiveLine(client, request)) {
        if (request == "EXIT") {
            cout << "Client disconnected.\n";
            break;
        }

        cout << "Received: " << request << endl;

        string response = calculate(request);

        sendLine(client, response);
        cout << "Sent: " << response << endl;
    }

    closesocket(client);
    closesocket(serverSocket);
    WSACleanup();

    return 0;
}
