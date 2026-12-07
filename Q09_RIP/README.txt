# Q9 – Dynamic Routing using RIP Version 2 (RIPv2)

## 1. Aim
To configure and verify dynamic routing using RIP version 2 in Cisco Packet Tracer.

## 2. Software Required
- Cisco Packet Tracer

## 3. Devices Required
- 2 Cisco 2911 Routers
- 2 Cisco 2960 Switches
- 2 PCs
- Copper Straight-Through and Copper Cross-Over cables

## 4. Network Topology

```text
PC0                         PC1
 |                           |
Switch0                     Switch1
 |                           |
R1 -------- Router Link ---- R2

             RIPv2
```

## 5. Step 1 – Create and Connect Topology

Add:
- 2 Routers (Cisco 2911)
- 2 Switches (Cisco 2960)
- 2 PCs

Connect using:

| From | To |
|---|---|
| PC0 Fa0 | Switch0 Fa0/1 |
| Switch0 Fa0/2 | R1 G0/0 |
| R1 G0/1 | R2 G0/1 |
| R2 G0/0 | Switch1 Fa0/2 |
| Switch1 Fa0/1 | PC1 Fa0 |

Cable types:
- PC-to-switch: Copper Straight-Through
- Switch-to-router: Copper Straight-Through
- Router-to-router: Copper Cross-Over

## 6. Step 2 – IP Addressing Table

### Router Configuration

| Router | Interface | IP Address | Subnet Mask |
|---|---|---|---|
| R1 | G0/0 | 192.168.1.1 | 255.255.255.0 |
| R1 | G0/1 | 10.0.0.1 | 255.255.255.252 |
| R2 | G0/0 | 192.168.2.1 | 255.255.255.0 |
| R2 | G0/1 | 10.0.0.2 | 255.255.255.252 |

### PC Configuration

| PC | IP Address | Subnet Mask | Default Gateway |
|---|---|---|---|
| PC0 | 192.168.1.10 | 255.255.255.0 | 192.168.1.1 |
| PC1 | 192.168.2.10 | 255.255.255.0 | 192.168.2.1 |

## 7. Step 3 – Configure R1 Interfaces

Open Router1 → CLI.

```text
enable
configure terminal

interface gigabitEthernet 0/0
ip address 192.168.1.1 255.255.255.0
no shutdown
exit

interface gigabitEthernet 0/1
ip address 10.0.0.1 255.255.255.252
no shutdown
exit

end
```

## 8. Step 4 – Configure R2 Interfaces

Open Router2 → CLI.

```text
enable
configure terminal

interface gigabitEthernet 0/0
ip address 192.168.2.1 255.255.255.0
no shutdown
exit

interface gigabitEthernet 0/1
ip address 10.0.0.2 255.255.255.252
no shutdown
exit

end
```

## 9. Step 5 – Verify Router Interfaces

Run on both routers:

```text
show ip interface brief
```

Expected:
- Interfaces have the correct IP addresses.
- Status: up
- Protocol: up

## 10. Step 6 – Configure RIPv2 on R1

Open R1 → CLI.

```text
enable
configure terminal

router rip
version 2
no auto-summary
network 192.168.1.0
network 10.0.0.0

end
write memory
```

## 11. Step 7 – Configure RIPv2 on R2

Open R2 → CLI.

```text
enable
configure terminal

router rip
version 2
no auto-summary
network 192.168.2.0
network 10.0.0.0

end
write memory
```

## 12. Step 8 – Configure PCs

### PC0
Open PC0 → Desktop → IP Configuration.

Enter:
- IP Address: `192.168.1.10`
- Subnet Mask: `255.255.255.0`
- Default Gateway: `192.168.1.1`

### PC1
Open PC1 → Desktop → IP Configuration.

Enter:
- IP Address: `192.168.2.10`
- Subnet Mask: `255.255.255.0`
- Default Gateway: `192.168.2.1`

## 13. Step 9 – Verify RIP Configuration

On both routers, run:

```text
show ip protocols
```

Check:
- Routing protocol is RIP.
- Sending and receiving version is 2.
- Advertised networks are correct.

## 14. Step 10 – Verify Routing Table

On R1 and R2, run:

```text
show ip route
```

Expected:
- R1 should learn `192.168.2.0/24` through RIP.
- R2 should learn `192.168.1.0/24` through RIP.
- RIP-learned routes are marked with `R`.

Example:

```text
R 192.168.2.0/24 [120/1] via 10.0.0.2
```

The exact output may vary.

## 15. Step 11 – Test End-to-End Connectivity

Open PC0 → Desktop → Command Prompt.

Test PC0 to PC1:

```text
ping 192.168.2.10
```

Expected:

```text
Packets: Sent = 4
Received = 4
Lost = 0
```

Test the reverse direction from PC1:

```text
ping 192.168.1.10
```

Both tests should succeed.

## 16. Step 12 – Save Project

Go to File → Save As.

Save as:

`Q9_RIPv2_Dynamic_Routing.pkt`

## 17. Screenshots to Include

1. Complete network topology.
2. R1 interface configuration.
3. R2 interface configuration.
4. `show ip interface brief` output.
5. RIPv2 configuration on both routers.
6. `show ip protocols` output.
7. `show ip route` showing RIP-learned routes.
8. Successful PC0-to-PC1 ping.
9. Successful PC1-to-PC0 ping.

## 18. Result

RIPv2 is successfully configured when both routers exchange routing information, learn remote LAN networks, and PCs on different networks communicate successfully.

## 19. Conclusion

This experiment demonstrates dynamic routing using RIP version 2. RIP is a distance-vector routing protocol that uses hop count as its routing metric. It allows routers to exchange routing information and communicate across different networks.