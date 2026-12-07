192.168.10.0/24 divided into four equal subnets: borrow 2 bits => /26, mask 255.255.255.192, block size 64.
1) 192.168.10.0/26 hosts .1-.62 broadcast .63
2) 192.168.10.64/26 hosts .65-.126 broadcast .127
3) 192.168.10.128/26 hosts .129-.190 broadcast .191
4) 192.168.10.192/26 hosts .193-.254 broadcast .255
Assign each Packet Tracer LAN a unique subnet and test ping.








# Q15 – Implement Subnetting and Test IP Addressing Schemes

## 1. Aim
To implement subnetting and test IP addressing schemes using Cisco Packet Tracer.

## 2. Software Required
- Cisco Packet Tracer

## 3. Step 1 – Subnet Calculation

Given network:

`192.168.10.0/24`

Divide it into 4 equal subnets.

- Original prefix: /24
- Number of required subnets: 4
- Borrowed bits: 2
- New prefix: /26
- Subnet mask: `255.255.255.192`
- Block size: 64

### Subnet Table

| Subnet | Network Address | Usable Host Range | Broadcast Address |
|---|---|---|---|
| 1 | 192.168.10.0/26 | .1 – .62 | .63 |
| 2 | 192.168.10.64/26 | .65 – .126 | .127 |
| 3 | 192.168.10.128/26 | .129 – .190 | .191 |
| 4 | 192.168.10.192/26 | .193 – .254 | .255 |

## 4. Step 2 – Create Network Topology

Add:
- 1 Cisco 2911 Router
- 1 Cisco 2960 Switch
- 4 PCs

Connect each PC to the switch using Copper Straight-Through cables. Connect the switch to Router G0/0 using Copper Straight-Through.

```text
             Router
                |
              Switch
          /    |    |    \
        PC1   PC2  PC3   PC4
```

## 5. Step 3 – IP Addressing Plan

For the basic connectivity test, use the first subnet.

| Device | IP Address | Subnet Mask | Default Gateway |
|---|---|---|---|
| Router G0/0 | 192.168.10.1 | 255.255.255.192 | — |
| PC1 | 192.168.10.10 | 255.255.255.192 | 192.168.10.1 |
| PC2 | 192.168.10.11 | 255.255.255.192 | 192.168.10.1 |
| PC3 | 192.168.10.12 | 255.255.255.192 | 192.168.10.1 |
| PC4 | 192.168.10.13 | 255.255.255.192 | 192.168.10.1 |

## 6. Step 4 – Configure Router

Open Router → CLI and enter:

```text
enable
configure terminal

interface gigabitEthernet 0/0
ip address 192.168.10.1 255.255.255.192
no shutdown
exit

end
write memory
```

## 7. Step 5 – Configure PCs

For each PC:

1. Click the PC.
2. Open Desktop → IP Configuration.
3. Select Static.
4. Enter the IP address, subnet mask and default gateway from the IP addressing table.

Repeat for all four PCs.

## 8. Step 6 – Verify Router Interface

On the router, run:

```text
show ip interface brief
```

Expected:
- G0/0 IP address: 192.168.10.1
- Status: up
- Protocol: up

## 9. Step 7 – Test Connectivity

Open PC1 → Desktop → Command Prompt.

Ping PC2:

```text
ping 192.168.10.11
```

Ping PC3:

```text
ping 192.168.10.12
```

Ping PC4:

```text
ping 192.168.10.13
```

Expected: successful replies with zero packet loss.

## 10. Step 8 – Verify Subnetting in Simulation Mode

1. Switch Packet Tracer from Realtime to Simulation mode.
2. Select Add Simple PDU (envelope icon).
3. Click PC1 and then PC2.
4. Click Auto Capture/Play.
5. Observe the ICMP packet movement.

## 11. Step 9 – Save Project

Select File → Save As.

Save as:

`Q15_Subnetting_IP_Addressing.pkt`

## 12. Screenshots to Include

1. Subnet calculation table.
2. Complete Packet Tracer topology.
3. Router IP configuration.
4. PC IP configuration.
5. Router interface verification.
6. Successful PC-to-PC ping.
7. Simulation mode showing ICMP packet movement.

## 13. Result
Subnetting of the 192.168.10.0/24 network into four /26 subnets was calculated, and IP addressing and connectivity were tested successfully in Cisco Packet Tracer.

## 14. Conclusion
This experiment demonstrates subnetting, subnet mask calculation, IP address assignment and connectivity testing using Cisco Packet Tracer.