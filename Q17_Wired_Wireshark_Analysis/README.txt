WIRESHARK PACKET ANALYSIS
1. Start Wireshark; choose Npcap Loopback Adapter for 127.0.0.1 or active Wi-Fi/Ethernet for two PCs.
2. Start capture, run a relevant client/server program, then stop capture.
3. Display filters: eth; ip; tcp; udp; tcp.port == 5310; udp.port == 5313.
4. Select a packet and expand Frame, Ethernet II, Internet Protocol Version 4, Transmission Control Protocol or User Datagram Protocol.
Fields to record:
Ethernet II: destination MAC (6 B), source MAC (6 B), EtherType (2 B).
IPv4: version, IHL, DSCP/ECN, total length, identification, flags/fragment offset, TTL, protocol, header checksum, source/destination IP.
TCP: source/destination ports, sequence number, acknowledgement number, data offset, flags (SYN/ACK/FIN/RST/PSH), window, checksum, urgent pointer, options.
UDP: source/destination ports, length, checksum.
Q14: demonstrate TCP and UDP captures; for wireless, capture on Wi-Fi interface (normal managed-mode captures may show Ethernet-like cooked framing rather than raw 802.11 unless monitor mode is supported).
Q17: repeat packet analysis on a wired Ethernet interface.
Take screenshots of packet list and expanded header tree for each protocol.






# Q17 – Packet Analysis using Wireshark (Wired Network)

## 1. Aim
To capture and analyze Ethernet, IP, TCP and UDP packet formats using Wireshark on a wired network.

## 2. Software Required
- Wireshark
- Npcap
- Windows PC with Ethernet connection

## 3. Step 1 – Connect to Wired Network
1. Connect your computer to a network using an Ethernet cable.
2. Open Command Prompt.
3. Execute:

```cmd
ipconfig
```

4. Identify the Ethernet adapter and its IPv4 address.

## 4. Step 2 – Start Wireshark Capture
1. Open Wireshark.
2. Select the active **Ethernet** interface.
3. Double-click it to start capturing.
4. Generate network traffic while capturing.

## 5. Step 3 – Generate Network Traffic

### ICMP traffic

```cmd
ping 8.8.8.8
```

If unavailable, ping your default gateway.

### TCP traffic
Open a browser and visit:

```text
https://example.com
```

### UDP traffic
Run your UDP chat or UDP file-transfer program while Wireshark is capturing.

## 6. Step 4 – Apply Display Filters

| Protocol | Wireshark Filter |
|---|---|
| Ethernet | `eth` |
| IPv4 | `ip` |
| TCP | `tcp` |
| UDP | `udp` |
| ICMP | `icmp` |
| DNS | `dns` |

Press Enter after entering each filter.

## 7. Step 5 – Analyze Ethernet Header

1. Apply filter:

```text
eth
```

2. Select a packet.
3. Expand **Ethernet II**.

Observe:
- Destination MAC Address
- Source MAC Address
- EtherType

## 8. Step 6 – Analyze IP Header

1. Apply:

```text
ip
```

2. Select an IPv4 packet.
3. Expand **Internet Protocol Version 4**.

Observe:
- Version
- Header Length
- Total Length
- Identification
- Flags
- TTL
- Protocol
- Header Checksum
- Source IP Address
- Destination IP Address

## 9. Step 7 – Analyze TCP Header

1. Apply:

```text
tcp
```

2. Select a TCP packet.
3. Expand **Transmission Control Protocol**.

Observe:
- Source Port
- Destination Port
- Sequence Number
- Acknowledgment Number
- TCP Flags (SYN, ACK, FIN, RST, PSH)
- Window Size
- Checksum
- Header Length

## 10. Step 8 – Analyze UDP Header

1. Apply:

```text
udp
```

2. Select a UDP packet.
3. Expand **User Datagram Protocol**.

Observe:
- Source Port
- Destination Port
- Length
- Checksum

UDP header size = 8 bytes.

## 11. Step 9 – Analyze Protocol Statistics

Open Wireshark:

### Protocol Hierarchy
Statistics → Protocol Hierarchy

Observe the distribution of captured protocols.

### Conversations
Statistics → Conversations → Ethernet / IPv4 / TCP / UDP tabs

Observe source, destination, packet count and byte count.

## 12. Step 10 – Save Capture

1. Select File → Save As.
2. Save as:

`Q17_Wired_Network_Analysis.pcapng`

## 13. Screenshots to Include

1. Ethernet interface selected in Wireshark.
2. Captured packet list.
3. Ethernet II header expanded.
4. IPv4 header expanded.
5. TCP header expanded.
6. UDP header expanded.
7. Protocol Hierarchy window.
8. Conversations statistics window.

## 14. Result
Ethernet, IPv4, TCP and UDP packets were captured and analyzed successfully using Wireshark on a wired network.

## 15. Conclusion
This experiment demonstrates packet capture and analysis on a wired network. Wireshark is used to inspect protocol headers and understand communication across the network layers.











Ethernet: Source MAC, Destination MAC, EtherType.



IP: Source IP, Destination IP, TTL, Protocol.



TCP: Source Port, Destination Port, Sequence Number, ACK, Flags.



UDP: Source Port, Destination Port, Length, Checksum.