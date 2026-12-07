
#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>

using namespace std;

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    string input;
    cout << "Enter hostname or IPv4 address: ";
    cin >> input;

    sockaddr_in address{};
    address.sin_family = AF_INET;

    // Check whether input is an IPv4 address
    if (InetPtonA(AF_INET, input.c_str(), &address.sin_addr) == 1)
    {
        // Reverse DNS lookup: IP to hostname
        char hostname[NI_MAXHOST];

        int result = getnameinfo(
            (sockaddr*)&address,
            sizeof(address),
            hostname,
            sizeof(hostname),
            nullptr,
            0,
            NI_NAMEREQD
        );

        if (result == 0)
            cout << "Hostname: " << hostname << endl;
        else
            cout << "Reverse DNS lookup failed." << endl;
    }
    else
    {
        // Forward DNS lookup: hostname to IP
        addrinfo hints{}, *res = nullptr;
        hints.ai_family = AF_INET;
        hints.ai_socktype = SOCK_STREAM;

        int result = getaddrinfo(
            input.c_str(), nullptr, &hints, &res
        );

        if (result != 0)
        {
            cout << "DNS lookup failed." << endl;
        }
        else
        {
            cout << "IP addresses:" << endl;

            for (addrinfo* p = res; p != nullptr; p = p->ai_next)
            {
                char ip[INET_ADDRSTRLEN];

                sockaddr_in* ipv4 =
                    (sockaddr_in*)p->ai_addr;

                InetNtopA(
                    AF_INET,
                    &ipv4->sin_addr,
                    ip,
                    sizeof(ip)
                );

                cout << ip << endl;
            }

            freeaddrinfo(res);
        }
    }

    WSACleanup();
    return 0;
}
