# Q2 – Small Network Setup & Networking Commands

## Part A: Windows Networking Commands

Run these commands in PowerShell, one by one:

```powershell
ipconfig /all
ping google.com
arp -a
netstat -ano
nslookup google.com
route print
tracert google.com
nbtstat -n
pathping google.com
nmap -sn 192.168.1.0/24
```

## Part B: Cisco Packet Tracer

### Step 1: Add Devices
- 1 Router (1941)
- 1 Switch (2960)
- 2 PCs

### Step 2: Connect Devices
Use Copper Straight-Through cables:

- PC0 Fa0 → Switch Fa0/1
- PC1 Fa0 → Switch Fa0/2
- Router G0/0 → Switch Fa0/3

### Step 3: Configure Router

Open Router → CLI. Skip the initial setup wizard (answer `no` to optional setup prompts).

```text
enable
configure terminal
interface gigabitEthernet 0/0
ip address 192.168.1.1 255.255.255.0
no shutdown
exit
end
```

Verify:

```text
show ip interface brief
```

### Step 4: Configure Switch Ports (Optional VLAN 10 demonstration)

Open Switch → CLI:

```text
enable
configure terminal
vlan 10
exit
interface range fastEthernet 0/1-3
switchport mode access
switchport access vlan 10
no shutdown
exit
end
```

Verify:

```text
show vlan brief
```

### Step 5: Configure PC IP Addresses

**PC0 → Desktop → IP Configuration**

- IP: `192.168.1.2`
- Subnet Mask: `255.255.255.0`
- Gateway: `192.168.1.1`

**PC1 → Desktop → IP Configuration**

- IP: `192.168.1.3`
- Subnet Mask: `255.255.255.0`
- Gateway: `192.168.1.1`

### Step 6: Test Connectivity

PC0 → Desktop → Command Prompt:

```text
ping 192.168.1.3
ping 192.168.1.1
```

Expected: 4 packets sent, 4 received, 0 lost.

### Step 7: Save
Save the Packet Tracer file as:

`Q2_Network_Configuration.pkt`

Keep screenshots of:
- Network topology
- Router configuration
- Switch VLAN configuration (if performed)
- Successful ping tests

**Note:** The router and PC ping tests are already verified. Complete the optional VLAN demonstration and save screenshots if required by your lab evaluation.