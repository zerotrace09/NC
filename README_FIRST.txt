VIT Pune CN Practical Pack - 19 Experiments
Windows 10/11 + VS Code + MSYS2 UCRT64 g++.
TCP compile: g++ file.cpp -o file.exe -lws2_32
UDP compile: g++ file.cpp -o file.exe -lws2_32
Threaded compile: g++ file.cpp -o file.exe -lws2_32 -pthread
Run server/receiver first. Same PC client IP: 127.0.0.1. For another PC use server IPv4 from ipconfig.
Allow Private-network firewall access. For same-PC Wireshark capture use Npcap Loopback Adapter;
for two PCs capture the active Wi-Fi/Ethernet interface.
Wireshark filters: tcp, udp, ip, eth, tcp.port == PORT, udp.port == PORT.
ARQ loss in Q5-Q7 is simulated in application logic over TCP, not actual link-layer packet loss.
Q2/Q8/Q9/Q15 are practical configuration guides; Q14/Q17 are Wireshark analysis guides.
These examples are educational practical implementations; test on your setup before assessment.
