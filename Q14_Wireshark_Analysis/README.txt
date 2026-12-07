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






# Q14 – Analysis of Ethernet, IP, TCP and UDP Packet Formats

## 1. Aim
To capture and analyze Ethernet, IP, TCP and UDP packet formats using Wireshark in wired/wireless peer-to-peer networks.

## 2. Software Required
- Wireshark
- Npcap (installed with Wireshark)
- Windows Command Prompt
- Internet or a local network connection

## 3. Step 1 – Start Wireshark Capture

1. Open Wireshark.
2. Identify the active network interface:
   - Ethernet for a wired connection.
   - Wi-Fi for a wireless connection.
3. Double-click the active interface to start capturing packets.
4. Generate network traffic while the capture is running.

## 4. Step 2 – Generate Network Traffic

Open Command Prompt and execute:

### Generate ICMP traffic

```cmd
ping 8.8.8.8
```

If this does not work, ping your default gateway:

```cmd
ipconfig
ping <default-gateway-IP>
```

### Generate TCP traffic

Open a website in your browser, such as:

```text
https://example.com
```

### Generate UDP traffic

Run your UDP file-transfer or UDP chat application from Q13 or Q19 while Wireshark is capturing.

## 5. Step 3 – Stop Capture

1. Return to Wireshark.
2. Click the red Stop button.
3. Wait for the captured packet list to appear.

## 6. Step 4 – Apply Display Filters

Enter the following filters in the Wireshark Display Filter bar.

| Protocol | Display Filter |
|---|---|
| Ethernet frames | `eth` |
| IPv4 | `ip` |
| TCP | `tcp` |
| UDP | `udp` |
| ICMP | `icmp` |
| DNS | `dns` |
| TCP port 5000 | `tcp.port == 5000` |
| UDP port 5003 | `udp.port == 5003` |

Press Enter after entering each filter.

## 7. Step 5 – Analyze Ethernet Header

1. Apply the filter:

```text
eth
```

2. Select any packet.
3. Expand **Ethernet II** in the Packet Details pane.

Observe these fields:

| Field | Size |
|---|---:|
| Destination MAC Address | 6 bytes |
| Source MAC Address | 6 bytes |
| EtherType | 2 bytes |

Ethernet frame also contains payload and may contain an FCS, which is not always captured.

## 8. Step 6 – Analyze IPv4 Header

1. Apply:

```text
ip
```

2. Select an IPv4 packet.
3. Expand **Internet Protocol Version 4**.

Observe:

- Version
- Header Length (IHL)
- DSCP/ECN
- Total Length
- Identification
- Flags
- Fragment Offset
- Time to Live (TTL)
- Protocol
- Header Checksum
- Source IP Address
- Destination IP Address
- Options (if present)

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
- Header Length / Data Offset
- Flags: SYN, ACK, FIN, RST, PSH, URG
- Window Size
- Checksum
- Urgent Pointer
- Options

## 10. Step 8 – Analyze UDP Header

1. Apply:

```text
udp
```

2. Select a UDP packet.
3. Expand **User Datagram Protocol**.

Observe:

| Field | Size |
|---|---:|
| Source Port | 2 bytes |
| Destination Port | 2 bytes |
| Length | 2 bytes |
| Checksum | 2 bytes |

The UDP header is 8 bytes, followed by application data.

## 11. Step 9 – Inspect Packet Bytes

1. Select a captured packet.
2. Click individual protocol fields in the Packet Details pane.
3. Observe the corresponding highlighted bytes in the Packet Bytes pane.
4. Record the field value and byte offset.

## 12. Step 10 – Save Capture

1. Select File → Save As.
2. Save the capture as:

`Q14_Packet_Format_Analysis.pcapng`

## 13. Screenshots to Include

1. Wireshark interface showing captured packets.
2. Ethernet II header expanded.
3. IPv4 header expanded.
4. TCP header expanded.
5. UDP header expanded.
6. Packet Bytes pane showing selected field.
7. Display filters and their corresponding packet results.

## 14. Observation Table

| Protocol | Fields to Observe |
|---|---|
| Ethernet | Source MAC, Destination MAC, EtherType |
| IPv4 | Source IP, Destination IP, TTL, Protocol |
| TCP | Source Port, Destination Port, Sequence Number, ACK, Flags |
| UDP | Source Port, Destination Port, Length, Checksum |

## 15. Result
Ethernet, IPv4, TCP and UDP packets were captured and analyzed successfully using Wireshark.

## 16. Conclusion
This experiment demonstrates packet capture and protocol-header analysis using Wireshark. It helps understand the structure and function of Ethernet, IP, TCP and UDP headers.











Ethernet: Source MAC, Destination MAC, EtherType.



IP: Source IP, Destination IP, TTL, Protocol.



TCP: Source Port, Destination Port, Sequence Number, ACK, Flags.



UDP: Source Port, Destination Port, Length, Checksum.