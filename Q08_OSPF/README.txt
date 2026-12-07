# Q8 – Dynamic Routing using Single-Area OSPFv2

## 1. Aim
To configure and verify dynamic routing using OSPFv2 in a single area (Area 0) using Cisco Packet Tracer.

## 2. Software Required
- Cisco Packet Tracer

## 3. Devices Required
- 3 Cisco 2911 Routers
- 3 Cisco 2960 Switches
- 3 PCs
- Copper Straight-Through and Copper Cross-Over cables

## 4. Network Topology

```text
PC4             PC5             PC6
 |               |               |
Switch2         Switch3         Switch4
 |               |               |
Router3 -------- Router4 -------- Router5
             OSPF Area 0
```

## 5. Step 1 – Create and Connect Topology

Add the devices and connect:

| From | To |
|---|---|
| PC4 Fa0 | Switch2 Fa0/1 |
| Switch2 Fa0/2 | Router3 G0/0 |
| PC5 Fa0 | Switch3 Fa0/1 |
| Switch3 Fa0/2 | Router4 G0/0 |
| PC6 Fa0 | Switch4 Fa0/1 |
| Switch4 Fa0/2 | Router5 G0/0 |
| Router3 G0/1 | Router4 G0/1 |
| Router4 G0/2 | Router5 G0/1 |

Use Copper Straight-Through for PC/switch/router LAN connections and Copper Cross-Over for router-to-router connections.

## 6. Step 2 – IP Addressing Table

### Router IP Configuration

| Router | Interface | IP Address | Subnet Mask |
|---|---|---|---|
| Router3 | G0/0 | 192.168.1.1 | 255.255.255.0 |
| Router3 | G0/1 | 10.0.12.1 | 255.255.255.252 |
| Router4 | G0/0 | 192.168.2.1 | 255.255.255.0 |
| Router4 | G0/1 | 10.0.12.2 | 255.255.255.252 |
| Router4 | G0/2 | 10.0.23.1 | 255.255.255.252 |
| Router5 | G0/0 | 192.168.3.1 | 255.255.255.0 |
| Router5 | G0/1 | 10.0.23.2 | 255.255.255.252 |

### PC IP Configuration

| PC | IP Address | Subnet Mask | Default Gateway |
|---|---|---|---|
| PC4 | 192.168.1.10 | 255.255.255.0 | 192.168.1.1 |
| PC5 | 192.168.2.10 | 255.255.255.0 | 192.168.2.1 |
| PC6 | 192.168.3.10 | 255.255.255.0 | 192.168.3.1 |

## 7. Step 3 – Check Router Interfaces

Open each Router → CLI.

```text
enable
show ip interface brief
```

Check that the required interfaces exist:
- Router3: G0/0, G0/1
- Router4: G0/0, G0/1, G0/2
- Router5: G0/0, G0/1

Ensure the cables are connected to the same interfaces listed in the addressing table.

## 8. Step 4 – Configure Router3

Open Router3 → CLI.

```text
enable
configure terminal

interface gigabitEthernet 0/0
ip address 192.168.1.1 255.255.255.0
no shutdown
exit

interface gigabitEthernet 0/1
ip address 10.0.12.1 255.255.255.252
no shutdown
exit

router ospf 1
network 192.168.1.0 0.0.0.255 area 0
network 10.0.12.0 0.0.0.3 area 0
end

write memory
```

## 9. Step 5 – Configure Router4

Open Router4 → CLI.

```text
enable
configure terminal

interface gigabitEthernet 0/0
ip address 192.168.2.1 255.255.255.0
no shutdown
exit

interface gigabitEthernet 0/1
ip address 10.0.12.2 255.255.255.252
no shutdown
exit

interface gigabitEthernet 0/2
ip address 10.0.23.1 255.255.255.252
no shutdown
exit

router ospf 1
network 192.168.2.0 0.0.0.255 area 0
network 10.0.12.0 0.0.0.3 area 0
network 10.0.23.0 0.0.0.3 area 0
end

write memory
```

## 10. Step 6 – Configure Router5

Open Router5 → CLI.

```text
enable
configure terminal

interface gigabitEthernet 0/0
ip address 192.168.3.1 255.255.255.0
no shutdown
exit

interface gigabitEthernet 0/1
ip address 10.0.23.2 255.255.255.252
no shutdown
exit

router ospf 1
network 192.168.3.0 0.0.0.255 area 0
network 10.0.23.0 0.0.0.3 area 0
end

write memory
```

## 11. Step 7 – Configure PCs

For each PC:

1. Click the PC.
2. Open Desktop → IP Configuration.
3. Enter the IP address, subnet mask and default gateway from the PC IP Configuration table above.

Repeat for PC4, PC5 and PC6.

## 12. Step 8 – Verify Router Interfaces

On each router, run:

```text
show ip interface brief
```

Expected:
- Configured interfaces have their assigned IP addresses.
- Status should be up.
- Protocol should be up.

## 13. Step 9 – Verify OSPF Neighbours

Run on all three routers:

```text
show ip ospf neighbor
```

Expected:
- Router3 should form 1 neighbour (Router4).
- Router4 should form 2 neighbours (Router3 and Router5).
- Router5 should form 1 neighbour (Router4).
- Neighbour state should reach FULL.

## 14. Step 10 – Verify Routing Table

Run on each router:

```text
show ip route
```

Look for routes marked with **O**, which indicates routes learned through OSPF.

Examples:
- Router3 should learn the LAN networks 192.168.2.0/24 and 192.168.3.0/24.
- Router4 should learn 192.168.1.0/24 and 192.168.3.0/24.
- Router5 should learn 192.168.1.0/24 and 192.168.2.0/24.

## 15. Step 11 – Test End-to-End Connectivity

Open PC4 → Desktop → Command Prompt.

Test PC4 to PC5:

```text
ping 192.168.2.10
```

Test PC4 to PC6:

```text
ping 192.168.3.10
```

Expected result:

```text
Packets: Sent = 4
Received = 4
Lost = 0
```

If the first ping times out, repeat it after ARP resolution.

## 16. Step 12 – Save Project

Go to File → Save As.

Save as:

`Q8_Single_Area_OSPFv2.pkt`

## 17. Screenshots to Include

1. Complete three-router topology.
2. Router3 interface configuration and verification.
3. Router4 interface configuration and verification.
4. Router5 interface configuration and verification.
5. OSPF configuration on the routers.
6. `show ip ospf neighbor` output.
7. `show ip route` showing OSPF routes.
8. Successful PC4-to-PC5 and PC4-to-PC6 ping results.

## 18. Result

OSPFv2 single-area routing is successfully configured when all routers establish OSPF neighbour relationships, learn remote LAN routes dynamically, and end-to-end ping tests succeed.

## 19. Conclusion

This experiment demonstrates dynamic routing using OSPFv2 in Area 0. OSPF exchanges routing information between routers and calculates the shortest paths, enabling communication between different LAN networks.