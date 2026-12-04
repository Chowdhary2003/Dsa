# Computer Networking (CN) Interview Preparation

> A structured, interview-focused reference for software engineers and developers.
>
> **Goal:** understand the concept, explain it clearly in 30–60 seconds, compare it with related concepts, and recall it quickly during revision.

## How to use this guide

1. **Learn by section.** Read the short answer, then explain it aloud without looking.
2. **Use comparisons.** For questions such as TCP vs UDP or switch vs router, learn the contrast rather than memorising two isolated definitions.
3. **Practise retrieval.** Use the self-test at the end before checking the relevant section.
4. **Revise in intervals.** Revisit difficult topics after 1 day, 3 days, 7 days, and 14 days.
5. **Connect concepts to a real request.** The “What happens when you enter a URL?” flow ties DNS, IP, TCP, TLS, HTTP, load balancing, and CDNs together.

### Contents

- [1. Networking fundamentals](#1-networking-fundamentals)
- [2. Network models and data flow](#2-network-models-and-data-flow)
- [3. Network devices](#3-network-devices)
- [4. IP addressing and subnetting](#4-ip-addressing-and-subnetting)
- [5. MAC addressing, ARP, and Ethernet](#5-mac-addressing-arp-and-ethernet)
- [6. Transport layer: TCP, UDP, and ports](#6-transport-layer-tcp-udp-and-ports)
- [7. Routing](#7-routing)
- [8. Network services](#8-network-services)
- [9. Application protocols and web communication](#9-application-protocols-and-web-communication)
- [10. Network security](#10-network-security)
- [11. Switching, VLANs, and loops](#11-switching-vlans-and-loops)
- [12. Wireless networking](#12-wireless-networking)
- [13. Network troubleshooting](#13-network-troubleshooting)
- [14. Performance and modern networking](#14-performance-and-modern-networking)
- [15. End-to-end flow: what happens when you enter a URL?](#15-end-to-end-flow-what-happens-when-you-enter-a-url)
- [16. Quick-revision sheets](#16-quick-revision-sheets)
- [17. Active-recall self-test](#17-active-recall-self-test)

---

# 1. Networking fundamentals

### 1. What is a computer network?

A computer network is a group of two or more interconnected devices that communicate and share data or resources, such as files, printers, and internet access. **The internet is a network of networks.**

### 2. What are the main types of networks?

| Type | Full form | Typical coverage |
|---|---|---|
| PAN | Personal Area Network | A person's nearby devices |
| LAN | Local Area Network | Room, home, office, or campus |
| MAN | Metropolitan Area Network | City or metropolitan area |
| WAN | Wide Area Network | Large geographic areas, such as countries |

### 3. LAN vs MAN vs WAN

- **LAN:** small geographical area, commonly used within a home, office, or campus.
- **MAN:** connects networks across a city or metropolitan area.
- **WAN:** connects networks over large distances, such as a company's offices across countries. The internet is the largest example of a WAN.

### 4. What is network topology?

Network topology is the physical or logical arrangement of devices (nodes) and their connections. Common types are **bus, star, ring, mesh, and hybrid**.

### 5. What is client-server architecture?

A client requests a resource or service, and a central server processes the request and responds. For example, a browser requests a web page from a web server.

### 6. What is peer-to-peer (P2P) architecture?

In a peer-to-peer network, devices have equal status and can act as both clients and servers. They share resources directly without relying on one central server, as in some file-sharing applications.

### 7. What is a network protocol?

A network protocol is a set of rules that defines how devices exchange data, including message format, order, and error handling. Examples include **HTTP, TCP, IP, and FTP**.

### 8. Bandwidth vs latency vs throughput

| Concept | Meaning | Simple way to remember |
|---|---|---|
| Bandwidth | Maximum capacity of a connection, usually measured in bits per second (bps) | How wide the road is |
| Latency | Time taken for data to travel from source to destination | How long the journey takes |
| Throughput | Actual amount of data successfully transferred per unit of time | How much traffic actually gets through |

Throughput is often lower than bandwidth because of congestion and protocol overhead. A connection can have high bandwidth but still have high latency.

---

# 2. Network models and data flow

### 9. What is the OSI model?

The **Open Systems Interconnection (OSI) model** is a seven-layer conceptual framework used to understand and standardise network communication. Each layer has a specific responsibility.

### 10. What are the seven layers of the OSI model?

| Layer (top to bottom) | Name | Main responsibility | Examples from the notes |
|---:|---|---|---|
| 7 | Application | Network services used by applications | HTTP, DNS, SMTP |
| 6 | Presentation | Data formatting, encryption, and compression | TLS, JPEG |
| 5 | Session | Establishes, manages, and terminates sessions | RPC sessions |
| 4 | Transport | End-to-end delivery, segmentation, and transport control | TCP, UDP |
| 3 | Network | Logical addressing and routing between networks | IP, routers |
| 2 | Data Link | Local node-to-node delivery, framing, and MAC addressing | Ethernet, switches |
| 1 | Physical | Transmits raw bits over cables or wireless signals | Cables, radio signals |

**Bottom-to-top mnemonic:** *Please Do Not Throw Sausage Pizza Away*.

**Interview tip:** Be able to name the layers in both directions and explain the job of each in one sentence.

### 11. What is the TCP/IP model?

The TCP/IP model describes the architecture used by the internet. It is commonly represented as four layers:

| TCP/IP layer | Responsibility | Approximate OSI mapping |
|---|---|---|
| Application | Application-level network services | OSI layers 5–7 |
| Transport | End-to-end communication | OSI layer 4 |
| Internet | Logical addressing and routing | OSI layer 3 |
| Network Access / Link | Local network delivery and physical transmission | OSI layers 1–2 |

### 12. OSI vs TCP/IP

| OSI | TCP/IP |
|---|---|
| Seven layers | Four layers in the common model |
| Primarily a conceptual/reference model | Practical protocol architecture used by the internet |
| Separates Application, Presentation, and Session | Combines those functions in the Application layer |
| Separates Data Link and Physical | Combines them in the Link / Network Access layer |

### 13. What is data encapsulation?

Data encapsulation is the process of adding protocol-specific information, such as headers, as data moves down the network layers. Each layer wraps the data received from the layer above with the information needed for its own function.

### 14. What is a PDU (Protocol Data Unit)?

A PDU is the unit of data handled at a particular network layer. Common names are:

| Layer | PDU name |
|---|---|
| Application | Data |
| Transport | Segment (TCP) / Datagram (UDP) |
| Network | Packet |
| Data Link | Frame |
| Physical | Bits |

---

# 3. Network devices

### 15. What is a hub?

A hub is a basic **Layer 1 (Physical)** device. It repeats incoming signals to all connected ports rather than selecting a specific destination. Devices connected through a hub share a collision domain.

### 16. What is a switch?

A switch commonly operates at **Layer 2 (Data Link)** and forwards Ethernet frames based on destination MAC addresses. It learns which MAC addresses are reachable through which ports and reduces unnecessary traffic compared with a hub.

### 17. What is a router?

A router operates at **Layer 3 (Network)** and forwards packets between different networks using IP addresses and routing information.

### 18. Hub vs switch vs router

| Device | Typical layer | Uses | Main job |
|---|---:|---|---|
| Hub | 1 | Physical signals | Repeats incoming data to all ports |
| Switch | 2 | MAC addresses | Forwards frames within a local network |
| Router | 3 | IP addresses | Forwards packets between networks |

**Memory hook:** hub = everyone; switch = intended local device; router = another network.

### 19. What is a bridge?

A bridge connects network segments and filters traffic using MAC addresses. It operates at the Data Link layer and can reduce unnecessary traffic between segments.

### 20. What is a gateway?

A gateway connects networks that may use different protocols or architectures. Depending on its function, it can operate across multiple layers and translate between systems.

### 21. What is a Network Interface Card (NIC)?

A NIC is the hardware interface that connects a device to a network, over Ethernet or wireless. A network interface has a MAC address and handles network communication at the interface level.

### 22. What is a repeater?

A repeater regenerates a signal so it can travel a longer distance. It operates at the Physical layer and does not inspect the meaning of the data.

---

# 4. IP addressing and subnetting

### 23. What is an IP address?

An IP address is a logical address used to identify an interface on an IP network so that packets can be addressed and routed to it. Examples are `192.168.1.10` (IPv4) and `2001:db8::1` (IPv6).

### 24. IPv4 vs IPv6

| IPv4 | IPv6 |
|---|---|
| 32-bit address | 128-bit address |
| Written as four decimal octets, e.g. `192.168.1.1` | Written in hexadecimal groups separated by colons, e.g. `2001:db8::1` |
| About 4.3 billion possible addresses | Vastly larger address space |
| Address availability became a major limitation | Designed to provide a much larger address space and supports features such as auto-configuration |

### 25. What are the classes of IPv4 addresses?

The traditional classful scheme divides IPv4 addresses into five classes:

| Class | First-octet range | General purpose |
|---|---:|---|
| A | 1–126 | Large networks |
| B | 128–191 | Medium-sized networks |
| C | 192–223 | Smaller networks |
| D | Not specified in the notes | Multicast |
| E | Not specified in the notes | Experimental |

Classful addressing is largely superseded by CIDR in modern network design, but the classes may still appear in interview questions.

### 26. What is a subnet mask?

A subnet mask is a 32-bit value that identifies which bits of an IPv4 address represent the network portion and which represent the host portion. For example, `255.255.255.0` is equivalent to `/24`.

### 27. What is subnetting?

Subnetting divides a larger IP network into smaller subnetworks. It helps organise networks, manage address allocation, and separate broadcast domains.

### 28. What is CIDR notation?

**Classless Inter-Domain Routing (CIDR)** represents an IP network with a prefix length. For example, `192.168.1.0/24` means the first 24 bits identify the network.

### 29. How many usable hosts fit in a `/24` IPv4 subnet?

A `/24` leaves 8 bits for host addresses:

- Total addresses: `2⁸ = 256`
- In a conventional IPv4 subnet, subtract the network and broadcast addresses.
- **Usable host addresses: 256 − 2 = 254**

### 30. What is a default gateway?

A default gateway is the router address a device uses to send packets to destinations outside its local subnet. It is the usual exit point from the local network.

### 31. Public IP vs private IP

- **Public IP:** globally unique and routable on the public internet.
- **Private IP:** used inside private networks and not directly routable on the public internet.

The private IPv4 ranges are:

| Range | CIDR |
|---|---|
| `10.0.0.0` – `10.255.255.255` | `10.0.0.0/8` |
| `172.16.0.0` – `172.31.255.255` | `172.16.0.0/12` |
| `192.168.0.0` – `192.168.255.255` | `192.168.0.0/16` |

### 32. What is a broadcast address?

An IPv4 broadcast address is used to send a packet to all hosts in a subnet. In a conventional subnet, it is the address with all host bits set to `1` (the highest address in that subnet).

### 33. What is a loopback address?

The IPv4 loopback address `127.0.0.1` sends traffic back to the same machine. It is useful for testing local network software without sending traffic onto an external network.

---

# 5. MAC addressing, ARP, and Ethernet

### 34. What is a MAC address?

A **Media Access Control (MAC) address** is a Layer 2 address assigned to a network interface. A commonly used Ethernet MAC address is 48 bits long and is written in hexadecimal, for example `00:1A:2B:3C:4D:5E`.

### 35. MAC address vs IP address

| MAC address | IP address |
|---|---|
| Used for delivery on the local link / network | Used for logical addressing and routing across networks |
| Layer 2 concept | Layer 3 concept |
| Associated with a network interface | Assigned or configured for an interface on a network |
| Common Ethernet MAC format is 48 bits | IPv4 is 32 bits; IPv6 is 128 bits |

### 36. What is ARP?

**Address Resolution Protocol (ARP)** finds the MAC address associated with a known IPv4 address on the local network. It allows a device to prepare a local Ethernet frame for the destination.

### 37. How does ARP work?

1. A device checks whether it already has the IP-to-MAC mapping cached.
2. If it does not, it broadcasts an ARP request asking which device owns the target IP address.
3. The device with that IP replies with its MAC address.
4. The requester stores the mapping in its ARP cache for future use.

### 38. What is an ARP cache?

An ARP cache is a temporary table of IP-to-MAC address mappings. It avoids sending a new ARP request every time the same local destination is contacted.

### 39. What is RARP?

**Reverse Address Resolution Protocol (RARP)** was used to discover an IP address from a known MAC address, for example by diskless workstations during boot. 

### 40. What is an Ethernet frame?

An Ethernet frame is the Data Link layer data unit. It contains fields such as destination and source MAC addresses, a type/length field, payload, and a Frame Check Sequence (FCS).

### 41. What is the purpose of the FCS field?

The **Frame Check Sequence (FCS)** contains a CRC-based value used for error detection. The receiver checks the frame's FCS to detect corruption during transmission.

---

# 6. Transport layer: TCP, UDP, and ports

### 42. What is TCP?

**Transmission Control Protocol (TCP)** is a connection-oriented transport protocol that provides reliable, ordered delivery of data. It uses sequence numbers, acknowledgements, retransmission, flow control, and congestion control.

### 43. What is UDP?

**User Datagram Protocol (UDP)** is a connectionless transport protocol with low overhead. It does not guarantee delivery, ordering, or retransmission, which can make it useful for latency-sensitive applications such as live audio/video and online games.

### 44. TCP vs UDP

| Feature | TCP | UDP |
|---|---|---|
| Connection | Connection-oriented | Connectionless |
| Delivery | Reliable, ordered delivery | No delivery or ordering guarantee |
| Overhead | More overhead | Lightweight, less overhead |
| Typical trade-off | Reliability and ordering | Lower overhead and latency-sensitive transmission |
| Examples from the notes | Web pages, email, file transfer | Video calls, live streaming, DNS, games |

### 45. What is the TCP three-way handshake?

The three-way handshake establishes a TCP connection and synchronises initial sequence numbers:

1. **SYN:** client requests a connection.
2. **SYN-ACK:** server acknowledges and sends its own SYN.
3. **ACK:** client acknowledges the server's SYN.

The connection is then established.

### 46. How does TCP close a connection?

A typical graceful TCP close uses a four-step exchange because each direction is closed independently:

1. One side sends **FIN**.
2. The other side sends **ACK**.
3. The other side sends its own **FIN** when ready.
4. The first side sends the final **ACK**.

### 47. What is a port number?

A port is a 16-bit number used by the transport layer to direct network traffic to a particular application or service on a device. Port numbers range from **0 to 65535**.

### 48. What are well-known ports?

Well-known ports are in the range **0–1023** and are associated with widely used services.

| Service | Port | Purpose |
|---|---:|---|
| FTP control | 21 | File Transfer Protocol control connection |
| FTP data | 20 | Traditional FTP data connection |
| SSH | 22 | Secure remote access |
| Telnet | 23 | Remote terminal access |
| SMTP | 25 | Sending email between servers |
| DNS | 53 | Domain name resolution |
| HTTP | 80 | Web traffic without TLS |
| HTTPS | 443 | HTTP secured with TLS |

### 49. What is a socket?

A socket is a communication endpoint commonly represented by an IP address and a port, such as `192.168.1.10:8080`. A network connection is identified by the communicating endpoints and transport protocol.

### 50. What is flow control in TCP?

Flow control prevents a sender from overwhelming the receiver. TCP uses a **sliding-window** mechanism: the receiver advertises how much data it can currently accept.

### 51. What is congestion control?

Congestion control prevents senders from overloading the network. TCP adjusts its sending rate in response to network conditions, using mechanisms such as slow start and congestion avoidance.

### 52. Flow control vs congestion control

| Flow control | Congestion control |
|---|---|
| Protects the receiver | Protects the network |
| Prevents the sender from sending more data than the receiver can handle | Prevents excessive traffic from overwhelming the network |
| Uses the receiver's advertised window | Uses congestion-control mechanisms such as slow start |

---

# 7. Routing

### 53. What is routing?

Routing is the process of selecting a path for packets to travel from a source network to a destination network. Routers use routing information to decide where to forward packets.

### 54. What is a routing table?

A routing table stores information routers use to make forwarding decisions. Entries can include destination networks, next hops, outgoing interfaces, and route metrics.

### 55. Static routing vs dynamic routing

| Static routing | Dynamic routing |
|---|---|
| Routes are configured manually | Routes are learned and updated using routing protocols |
| Predictable and gives administrators direct control | Can adapt automatically to topology or route changes |
| Requires manual maintenance when the network changes | Requires routing-protocol configuration and operation |

### 56. What is a routing protocol?

A routing protocol lets routers exchange routing information and learn paths to destination networks. Examples include **RIP, OSPF, EIGRP, and BGP**.

### 57. Distance vector vs link state routing

| Distance vector | Link state |
|---|---|
| Routers share route information with neighbours | Routers share link/topology information |
| Often uses a simpler metric such as hop count | Calculates paths using a topology database and an algorithm such as Dijkstra's |
| Example: RIP | Example: OSPF |

### 58. What is RIP?

**Routing Information Protocol (RIP)** is a distance-vector routing protocol that uses hop count as its metric. Its maximum usable hop count is 15; 16 represents an unreachable destination. The notes describe periodic updates at 30-second intervals.

### 59. What is OSPF?

**Open Shortest Path First (OSPF)** is a link-state routing protocol. It uses a cost metric commonly associated with interface bandwidth and calculates shortest paths using Dijkstra's algorithm. It is designed to scale beyond small RIP-style networks.

### 60. What is EIGRP?

**Enhanced Interior Gateway Routing Protocol (EIGRP)** is a Cisco-developed hybrid routing protocol combining distance-vector and link-state features. It uses metrics including bandwidth and delay.

### 61. What is BGP?

**Border Gateway Protocol (BGP)** is the path-vector protocol used to exchange routing information between autonomous systems on the internet. Its route selection is strongly influenced by routing policies and path attributes.

### 62. What is an autonomous system (AS)?

An autonomous system is a collection of IP networks under a common administrative control and routing policy. It is identified by an Autonomous System Number (ASN).

### 63. Interior vs exterior routing protocols

- **Interior Gateway Protocols (IGPs):** exchange routes within an autonomous system. Examples: RIP and OSPF.
- **Exterior Gateway Protocols (EGPs):** exchange routing information between autonomous systems. BGP is the internet's widely used inter-AS routing protocol.

---

# 8. Network services

### 64. What is DNS?

The **Domain Name System (DNS)** translates human-readable domain names, such as `www.example.com`, into IP addresses. It acts like the internet's phone book. DNS commonly uses UDP port 53.

### 65. How does DNS resolution work?

1. The client checks available local/cache information.
2. If it does not have an answer, it queries a DNS resolver.
3. The resolver returns a cached answer or follows the DNS hierarchy to locate the answer.
4. The IP address is returned to the client, which can then contact the destination.

### 66. What is DHCP?

**Dynamic Host Configuration Protocol (DHCP)** automatically provides network configuration to a device, typically including an IP address, subnet mask, default gateway, and DNS server.

### 67. How does DHCP work? Explain DORA.

DHCP commonly uses a four-step process known as **DORA**:

1. **Discover:** client broadcasts a request to find DHCP servers.
2. **Offer:** a server offers an IP configuration.
3. **Request:** the client requests the offered configuration.
4. **Acknowledge:** the server confirms the assignment.

### 68. What is NAT?

**Network Address Translation (NAT)** modifies IP address information as packets pass between networks. A common use is allowing devices with private IP addresses to share a public IP address when accessing the internet.

### 69. What is PAT?

**Port Address Translation (PAT)** is a form of NAT that uses port numbers to distinguish connections from multiple internal devices while sharing a public IP address. It is commonly used by home routers.

### 70. What are the benefits of NAT?

- Conserves public IPv4 addresses.
- Allows multiple private-network devices to share a public address.
- Hides internal addressing details from external networks.
- Makes it easier to change internal addressing without changing the public address.

### 71. Static vs dynamic IP configuration

- **Static configuration:** an administrator manually configures the IP address, subnet mask, gateway, and DNS settings.
- **Dynamic configuration:** DHCP assigns network settings automatically, reducing manual work and configuration errors.

---

# 9. Application protocols and web communication

### 72. What is HTTP?

**Hypertext Transfer Protocol (HTTP)** is an application-layer protocol used to transfer web pages and other resources. It follows a request-response model and conventionally uses port **80**.

### 73. What is HTTPS?

**HTTPS** is HTTP secured using TLS. TLS helps provide confidentiality through encryption, integrity protection, and server authentication using certificates. HTTPS conventionally uses port **443**.

### 74. HTTP vs HTTPS

| HTTP | HTTPS |
|---|---|
| Data is not protected by TLS | HTTP communication is protected by TLS |
| Conventionally uses port 80 | Conventionally uses port 443 |
| Does not provide TLS-based confidentiality or server authentication | Provides encryption, integrity protection, and server authentication through certificates |

### 75. What are common HTTP methods?

| Method | Typical purpose |
|---|---|
| GET | Retrieve a resource |
| POST | Submit data; commonly used to create a resource or trigger processing |
| PUT | Replace or update a resource |
| PATCH | Partially update a resource |
| DELETE | Remove a resource |

### 76. What are common HTTP status codes?

| Code | Meaning |
|---:|---|
| 200 | OK — request succeeded |
| 201 | Created — resource created successfully |
| 301 | Moved Permanently — resource has a permanent redirect |
| 400 | Bad Request — client sent an invalid request |
| 401 | Unauthorized — authentication is required or has failed |
| 404 | Not Found — requested resource was not found |
| 500 | Internal Server Error — server encountered an unexpected condition |

### 77. What is FTP?

**File Transfer Protocol (FTP)** transfers files between computers over a network. Traditional FTP uses port **21** for control and port **20** for data transfer.

### 78. What is SMTP?

**Simple Mail Transfer Protocol (SMTP)** is used to send email, including transferring messages between mail servers. The notes list port **25** as its common port.

### 79. POP3 vs IMAP

| POP3 | IMAP |
|---|---|
| Commonly downloads email to a local device | Keeps mail on the server and synchronises it across devices |
| Often used for a primarily single-device workflow | Better suited to accessing the same mailbox from multiple devices |

### 80. What is SNMP?

**Simple Network Management Protocol (SNMP)** is used to monitor and manage network devices. It can expose information about device status, configuration, and performance for systems such as routers, switches, and servers.

### 81. What is Telnet?

Telnet provides command-line access to remote systems and conventionally uses port **23**. It sends data in plain text, so it is not appropriate for secure remote administration.

### 82. What is SSH?

**Secure Shell (SSH)** provides encrypted remote access to systems and conventionally uses port **22**. It is the secure alternative to Telnet for remote command-line access.

### 83. What is a CDN?

A **Content Delivery Network (CDN)** stores or caches copies of content—such as images, videos, and scripts—on geographically distributed servers. Users can receive content from a nearby server, reducing latency and load on the origin server.

---

# 10. Network security

### 84. What is a firewall?

A firewall monitors and controls incoming and outgoing network traffic according to configured security rules. It allows permitted traffic and blocks traffic that violates those rules.

### 85. What are the types of firewalls?

| Type | Main idea |
|---|---|
| Packet-filtering | Filters traffic using packet/header information such as addresses and ports |
| Stateful inspection | Tracks connection state when deciding whether traffic is allowed |
| Proxy / application firewall | Acts as an intermediary and can inspect application-level traffic |
| Next-generation firewall (NGFW) | Combines traditional firewalling with additional inspection and security features |

### 86. What is encryption?

Encryption transforms readable **plaintext** into unreadable **ciphertext** using an algorithm and key. It protects data confidentiality while the data is stored or transmitted.

### 87. Symmetric vs asymmetric encryption

| Symmetric encryption | Asymmetric encryption |
|---|---|
| Uses the same secret key to encrypt and decrypt | Uses a public/private key pair |
| Generally faster and suitable for bulk data | Generally slower; useful for key exchange and digital signatures |
| The secret key must be shared securely | The private key is kept secret; the public key can be shared |

### 88. What are SSL and TLS?

**TLS (Transport Layer Security)** is a cryptographic protocol that protects network communication through encryption, authentication, and integrity. **SSL (Secure Sockets Layer)** is its older predecessor.

### 89. What is a VPN?

A **Virtual Private Network (VPN)** creates an encrypted tunnel across a public network, such as the internet. It is commonly used for secure remote access to a private network.

### 90. Proxy vs VPN

| Proxy | VPN |
|---|---|
| Forwards requests for a particular application or traffic type | Creates an encrypted tunnel for device or network traffic, depending on configuration |
| Often used for filtering, caching, or acting as an intermediary | Commonly used for secure remote connectivity and traffic protection |
| Does not inherently encrypt all device traffic | Provides encryption within the VPN tunnel |

### 91. What is an IDS?

An **Intrusion Detection System (IDS)** monitors activity for suspicious behaviour and alerts administrators. Its primary role is detection and notification.

### 92. What is an IPS?

An **Intrusion Prevention System (IPS)** detects suspicious activity and can take action to block or prevent it.

### 93. IDS vs IPS

- **IDS:** detects and alerts.
- **IPS:** detects and can actively prevent or block suspicious traffic.

### 94. What is PKI?

**Public Key Infrastructure (PKI)** is the framework used to manage public-key cryptography and digital certificates. It includes certificate authorities (CAs), registration authorities (RAs), and digital certificates that help establish trust between communicating parties.

---

# 11. Switching, VLANs, and loops

### 95. What is a MAC address table?

A switch's MAC address table (also called a CAM table) maps learned MAC addresses to switch ports. The switch uses it to forward frames toward the correct port.

### 96. How does a switch learn MAC addresses?

When a frame arrives, the switch reads its **source MAC address** and records that address against the incoming port. It uses this table when forwarding later frames.

### 97. What is a VLAN?

A **Virtual Local Area Network (VLAN)** logically divides a physical switched network into separate Layer 2 broadcast domains. VLANs help organise devices, isolate groups, and reduce unnecessary broadcast traffic.

### 98. What is VLAN tagging?

VLAN tagging adds a VLAN identifier to an Ethernet frame. IEEE **802.1Q** is the common tagging standard used to identify VLAN traffic across shared network infrastructure.

### 99. What is a trunk port?

A trunk port carries traffic for multiple VLANs over one link, typically using 802.1Q tags. It is commonly used between switches or between a switch and another VLAN-aware device.

### 100. What is an access port?

An access port belongs to a single VLAN and is commonly used to connect an end device such as a computer or printer. The switch associates untagged incoming traffic on that port with the configured VLAN.

### 101. Access port vs trunk port

| Access port | Trunk port |
|---|---|
| Carries one VLAN for end-device connectivity | Carries multiple VLANs over one link |
| Typically sends/receives untagged frames from end devices | Uses VLAN tags to distinguish VLAN traffic |

### 102. What is Spanning Tree Protocol (STP)?

STP prevents Layer 2 switching loops by placing redundant paths into a blocking state while keeping a loop-free active topology. Redundant links can remain available as backups if the active topology changes.

---

# 12. Wireless networking

### 103. What is IEEE 802.11?

IEEE 802.11 is the family of standards used for wireless LAN communication, commonly known as Wi-Fi. Versions such as 802.11a/b/g/n/ac/ax differ in capabilities, supported bands, and performance.

### 104. What are the common Wi-Fi frequency bands?

| Band | Typical characteristics |
|---|---|
| 2.4 GHz | Longer range and better obstacle penetration, but generally more interference and less available capacity |
| 5 GHz | Generally higher speeds and more channels, but shorter range and weaker obstacle penetration than 2.4 GHz |

### 105. What is an SSID?

**Service Set Identifier (SSID)** is the name that identifies a Wi-Fi network. Devices use it to select the wireless network they want to join.

### 106. What is WPA?

**Wi-Fi Protected Access (WPA)** is a family of wireless security standards. WPA2 and WPA3 are newer and stronger than the outdated WEP standard; WPA3 is the newer generation.

---

# 13. Network troubleshooting

### 107. What is `ping` used for?

`ping` tests reachability by sending ICMP Echo Request messages and waiting for Echo Replies. It can also show round-trip time and packet loss.

### 108. What is `traceroute`?

`traceroute` shows the sequence of network hops toward a destination. It helps identify where a route is delayed or failing.

### 109. What do `ipconfig` and `ifconfig` do?

They display network-interface configuration, including details such as IP address, subnet mask, default gateway, and MAC address. `ipconfig` is commonly used on Windows; `ifconfig` is commonly used on Linux/Unix systems.

### 110. What is `nslookup`?

`nslookup` queries DNS to resolve domain names to IP addresses and can help investigate DNS configuration or resolution problems.

### 111. What is `netstat`?

`netstat` displays network information such as active connections, listening ports, routing tables, and network statistics. It is useful for inspecting connection and port behaviour.

### 112. What is Wireshark?

Wireshark is a network protocol analyser that captures and displays packet details. It is useful for debugging network communication, inspecting protocols, and investigating connectivity problems.

---

# 14. Performance and modern networking

### 113. What is QoS?

**Quality of Service (QoS)** manages and prioritises network traffic so that important applications receive appropriate treatment. It can help manage bandwidth, latency, and packet loss for different traffic classes.

### 114. What is load balancing?

Load balancing distributes incoming requests across multiple servers. It improves resource utilisation and throughput, helps avoid overloading one server, and can improve availability when a server fails.

### 115. What is network virtualization?

Network virtualization creates logical networks that are decoupled from the underlying physical hardware. Multiple isolated virtual networks can share the same physical infrastructure.

### 116. What is Software-Defined Networking (SDN)?

SDN separates the network **control plane** (decisions about where traffic should go) from the **data plane** (forwarding traffic). This makes network behaviour more programmable and centrally manageable.

### 117. What is cloud networking?

Cloud networking is the delivery and management of networking resources through a cloud platform. Examples include virtual networks, cloud load balancers, and connectivity services.

---

# 15. End-to-end flow: what happens when you enter a URL?

This is a high-value interview question because it connects several networking concepts.

1. **Browser cache:** the browser checks whether it can use a cached response or cached resources.
2. **DNS lookup:** the browser or operating system resolves the domain name to an IP address, using cached information or a DNS resolver.
3. **Transport connection:** for a typical TCP-based HTTPS connection, the client establishes TCP using the three-way handshake: SYN, SYN-ACK, ACK.
4. **TLS handshake:** the client and server negotiate TLS security, and the browser validates the server's certificate.
5. **HTTP request:** the browser sends an HTTP request, commonly a GET request for the resource.
6. **Server-side handling:** the request may pass through a CDN, firewall, or load balancer before reaching the application server.
7. **HTTP response:** the server returns a response containing a status code, headers, and (when applicable) a response body.
8. **Rendering and follow-up requests:** the browser processes the HTML and fetches referenced CSS, JavaScript, images, and other resources before rendering the page.

**Interview structure:** explain the sequence first, then expand on DNS, TCP, TLS, HTTP, or load balancing when the interviewer asks follow-up questions.

---

# 16. Quick-revision sheets

## A. Must-know comparisons

| Comparison | One-line distinction |
|---|---|
| OSI vs TCP/IP | Seven-layer reference model vs four-layer internet protocol model |
| TCP vs UDP | Reliable, ordered transport vs lightweight, best-effort datagrams |
| Flow vs congestion control | Protects the receiver vs protects the network |
| Bandwidth vs latency | Capacity vs time delay |
| Bandwidth vs throughput | Maximum capacity vs actual successful transfer rate |
| Hub vs switch | Repeats to all ports vs forwards using MAC addresses |
| Switch vs router | Connects devices within a LAN vs connects different networks |
| MAC vs IP | Local-link interface address vs logical, routable address |
| Public vs private IP | Internet-routable address vs internal-use address |
| Static vs dynamic routing | Manually configured routes vs routes learned through protocols |
| Distance vector vs link state | Shares route information with neighbours vs shares topology information |
| DNS vs DHCP | Resolves names to IPs vs assigns network configuration |
| NAT vs PAT | Address translation vs address translation distinguished using ports |
| HTTP vs HTTPS | HTTP without TLS vs HTTP protected by TLS |
| POP3 vs IMAP | Download-oriented mail access vs server-based synchronisation |
| Telnet vs SSH | Plain-text remote access vs encrypted remote access |
| IDS vs IPS | Detects and alerts vs detects and can block |
| Access vs trunk port | One VLAN vs multiple VLANs |
| Proxy vs VPN | Application/request intermediary vs encrypted network tunnel |

## B. Ports to memorise

| Port | Protocol / service |
|---:|---|
| 20 | FTP data (traditional FTP) |
| 21 | FTP control |
| 22 | SSH |
| 23 | Telnet |
| 25 | SMTP |
| 53 | DNS |
| 80 | HTTP |
| 443 | HTTPS |

## C. Numbers and facts to recall

| Fact | Value |
|---|---|
| OSI layers | 7 |
| TCP/IP layers (common model) | 4 |
| IPv4 address length | 32 bits |
| IPv6 address length | 128 bits |
| Common Ethernet MAC address length | 48 bits |
| Port number length | 16 bits |
| Port number range | 0–65535 |
| Well-known port range | 0–1023 |
| `/24` total IPv4 addresses | 256 |
| `/24` usable host addresses (conventional subnet) | 254 |
| RIP maximum usable hop count | 15 |
| DHCP sequence | Discover → Offer → Request → Acknowledge |
| TCP connection setup | SYN → SYN-ACK → ACK |
| Typical graceful TCP close | FIN → ACK → FIN → ACK |

## D. Layer-to-device / address mapping

| OSI layer | Remember |
|---|---|
| Layer 1 — Physical | Bits, cables, radio signals, hubs, repeaters |
| Layer 2 — Data Link | Frames, MAC addresses, Ethernet, switches, bridges |
| Layer 3 — Network | Packets, IP addresses, routing, routers |
| Layer 4 — Transport | TCP, UDP, ports, segments/datagrams |
| Layers 5–7 | Sessions, data representation, application services |

---

# 17. Active-recall self-test

Try answering these without reading the explanations above. Mark each one as **Strong**, **Needs review**, or **Not yet learned**.

## Fundamentals and models

1. What is a computer network, and why is the internet called a network of networks?
2. Explain PAN, LAN, MAN, and WAN with one example each.
3. What is the difference between bandwidth, latency, and throughput?
4. Name the seven OSI layers from bottom to top and explain each briefly.
5. How does the TCP/IP model map to the OSI model?
6. What are encapsulation and a PDU?

## Devices and addressing

7. Compare a hub, switch, and router.
8. What is the difference between a bridge and a router?
9. Compare IPv4 and IPv6.
10. What does `/24` mean, and how many usable IPv4 host addresses does it provide?
11. What are the private IPv4 ranges?
12. What is the role of a default gateway?
13. Compare MAC and IP addresses.
14. Explain ARP and the ARP cache.
15. What information is carried in an Ethernet frame, and what does FCS do?

## Transport and routing

16. Compare TCP and UDP, including one use case for each.
17. Explain the TCP three-way handshake.
18. How does TCP close a connection?
19. What is the difference between a port and a socket?
20. Compare flow control and congestion control.
21. What information is stored in a routing table?
22. Compare static and dynamic routing.
23. Compare distance-vector and link-state routing.
24. What are RIP, OSPF, EIGRP, and BGP used for?
25. What is an autonomous system?

## Services, protocols, and security

26. Explain DNS resolution.
27. Explain DHCP using DORA.
28. Compare NAT and PAT.
29. Compare HTTP and HTTPS. What role does TLS play?
30. Name the HTTP methods and explain common status codes: 200, 201, 301, 400, 401, 404, and 500.
31. Compare POP3 and IMAP.
32. Why is SSH preferred over Telnet?
33. Compare symmetric and asymmetric encryption.
34. Compare a firewall, IDS, and IPS.
35. Explain VLANs, access ports, trunk ports, and STP.

## Practical and system-level understanding

36. What commands would you use to check connectivity, DNS resolution, routing path, and active connections?
37. What is the role of a CDN?
38. How does a load balancer improve availability and resource utilisation?
39. What is SDN, and what is the control plane/data plane distinction?
40. Walk through what happens after a user enters an HTTPS URL in a browser.

---

## Source and editing notes

- This guide consolidates repeated questions and answers from the supplied notes into one topic-based reference.
- Repeated definitions have been merged; unique topics from both sets have been retained.
- Unrelated pasted advertisement content has been excluded.
- Answers have been streamlined for interview recall while retaining the source material's scope and terminology. Where a short clarification was needed to make a definition internally consistent, it has been phrased directly in the relevant answer.
