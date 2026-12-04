---
title: Computer Networks — Software Engineer Interview Guide
audience: Software engineers and developers
purpose: Learn, explain, and revise networking concepts for technical interviews
format: Markdown
---

# Computer Networks — Software Engineer Interview Guide

> A consolidated, interview-focused reference. Each topic starts with a concise answer you can say aloud, followed by the mechanism, important distinctions, and a recall cue.

## How to use this guide

1. **Learn the mental model.** Read the short answer, then understand the packet flow or mechanism. Avoid memorising paragraphs word for word.
2. **Practise speaking.** Explain each core topic aloud in 30–60 seconds. Use this order: **definition → how it works → trade-off or limitation → example**.
3. **Retrieve, do not reread.** Hide the answer and use the recall cue or self-test questions. Reopen the detailed explanation only when recall fails.
4. **Connect concepts.** Use the end-to-end request flow and scenario questions to explain how DNS, routing, transport, TLS, and HTTP work together.
5. **Revise on a schedule.** Review difficult topics on days **1, 3, 7, 14, and 30**. Spend more time answering from memory than rereading.

### Suggested study order

| Pass | Focus | Goal |
|---|---|---|
| 1 — Foundations | OSI/TCP-IP, encapsulation, switching, routing, IP/MAC, ARP | Explain how data moves through a network |
| 2 — Core protocols | IPv4/IPv6, subnetting, DHCP, DNS, TCP/UDP, handshake, sockets | Explain how a client finds and communicates with a service |
| 3 — Web request lifecycle | TLS/HTTPS, URL loading, caching, HTTP | Walk through what happens when a developer calls an API or opens a website |
| 4 — Operations and security | Traceroute, MTU, troubleshooting, VPN, access control, DDoS, incident response | Diagnose failures and discuss resilient designs |
| 5 — Interview practice | Rapid revision and self-test | Answer clearly without relying on notes |

## Contents

- [1. Networking foundations](#1-networking-foundations)
- [2. IP addressing and network configuration](#2-ip-addressing-and-network-configuration)
- [3. Transport layer](#3-transport-layer)
- [4. DNS, HTTPS, and browser networking](#4-dns-https-and-browser-networking)
- [5. Packet delivery and troubleshooting](#5-packet-delivery-and-troubleshooting)
- [6. Network security](#6-network-security)
- [7. Architecture and system-design scenarios](#7-architecture-and-system-design-scenarios)
- [8. Rapid revision](#8-rapid-revision)
- [9. Self-test questions](#9-self-test-questions)
- [10. Topics to add later](#10-topics-to-add-later)

---

# 1. Networking foundations

## 1.1 Explain the OSI model and the responsibility of each layer

**Interview answer**

The **Open Systems Interconnection (OSI) model** is a seven-layer reference model that separates the responsibilities involved in network communication. From Layer 7 to Layer 1, the layers are Application, Presentation, Session, Transport, Network, Data Link, and Physical. Each layer provides services to the layer above and relies on the layer below. Data is encapsulated as it moves down the sender's stack and de-encapsulated as it moves up the receiver's stack.

| Layer | Name | Main responsibility | Examples / associations |
|---:|---|---|---|
| 7 | Application | Network services used by application software | HTTP, DNS, SMTP, FTP |
| 6 | Presentation | Data representation, translation, encoding, compression, encryption-related representation | Character encoding, data formats |
| 5 | Session | Establishes, manages, and terminates communication dialogs | Dialog management and synchronization |
| 4 | Transport | Process-to-process delivery, segmentation, ports; may provide reliability, ordering, and flow control | TCP, UDP |
| 3 | Network | Logical addressing and routing between networks | IP; routers |
| 2 | Data Link | Framing, local-link addressing, and error detection | Ethernet, MAC addresses; Layer 2 switches |
| 1 | Physical | Carries bits as electrical, optical, or radio signals | Cables, connectors, radio, signaling |

**How to understand it**

- The sender moves data down the stack; each layer adds the control information it needs.
- The receiver processes that information in reverse order and passes the payload upward.
- Real Internet protocol stacks do not necessarily implement Session and Presentation as separate components. The OSI model is still useful for explaining responsibilities and troubleshooting.
- Example: a browser creates application data; transport carries it in a TCP segment, IP carries that in a packet, Ethernet or Wi-Fi carries it in a link-layer frame, and the physical medium transmits signals.

**Applied interview angle:** A global company's network uses all seven conceptual responsibilities: cables or Wi-Fi carry signals; Ethernet frames provide local delivery; IP routes between offices; TCP/UDP provide process delivery; and application protocols support email, web, and other services.

**Quick recall:** `Application → Presentation → Session → Transport → Network → Data Link → Physical` (Layers 7 → 1).

## 1.2 Compare the OSI model with the TCP/IP model

**Interview answer**

The **OSI model** is a seven-layer conceptual reference model. The **TCP/IP model** describes the Internet protocol suite and is commonly represented with four layers. TCP/IP combines OSI's Application, Presentation, and Session functions into its Application layer, and combines Data Link and Physical into its Link or Network Access layer. OSI is useful for learning and troubleshooting; TCP/IP reflects the architecture used by the Internet.

| TCP/IP model (4 layers) | Approximate OSI mapping | Examples |
|---|---|---|
| Application | Application + Presentation + Session | HTTP, DNS, SMTP |
| Transport | Transport | TCP, UDP |
| Internet | Network | IP |
| Link / Network Access | Data Link + Physical | Ethernet, Wi-Fi link functions |

Some teaching materials use a **five-layer TCP/IP view**, separating Physical and Data Link instead of combining them into Link.

**Quick recall:** OSI = 7-layer reference model; TCP/IP = commonly 4-layer Internet protocol model.

## 1.3 Explain encapsulation and de-encapsulation

**Interview answer**

**Encapsulation** adds protocol-specific control information as data moves down the sender's network stack. Each layer treats the data from the layer above as its payload and adds a header; some protocols also add a trailer. **De-encapsulation** is the reverse process at the receiver: each layer processes its control information and passes the remaining payload to the layer above.

```text
Application data
      ↓ add transport header
TCP segment / UDP datagram
      ↓ add IP header
IP packet
      ↓ add link-layer header and trailer
Ethernet frame
      ↓ transmit as
Bits / physical signals
```

For example, an HTTP message can be carried in a TCP segment, inside an IP packet, inside an Ethernet frame. Encapsulation lets each layer add information such as addresses, ports, sequencing, or integrity checks without requiring the application to manage lower-layer details.

**Quick recall:** sender = wrap data as it moves down; receiver = unwrap data as it moves up.

## 1.4 Differentiate a hub, a switch, and a router

**Interview answer**

A **hub** repeats incoming signals to its other ports without examining addresses. A **Layer 2 switch** forwards Ethernet frames based on destination MAC addresses, using its MAC address table. A **router** forwards IP packets between networks by consulting its routing table and selecting a next hop or outgoing interface.

| Device | Typical layer | What it forwards | Forwarding basis | Typical scope |
|---|---|---|---|---|
| Hub | Layer 1 | Bits / physical signals | Repeats the signal; no address lookup | Connected physical segment |
| Layer 2 switch | Layer 2 | Ethernet frames | Destination MAC and MAC table | LAN / VLAN |
| Router | Layer 3 | IP packets | Destination IP and routing table | Between IP networks |

**Important switch behavior**

- **Known unicast:** forward to the port associated with the destination MAC.
- **Unknown unicast:** flood within the relevant VLAN, except the incoming port.
- **Broadcast:** flood within the relevant VLAN, except the incoming port.
- VLANs can create separate broadcast domains. A router separates broadcast domains and routes traffic between IP networks.

**Quick recall:** hub repeats; switch uses MAC; router uses IP.

## 1.5 What is the difference between a Layer 2 switch and a Layer 3 switch?

**Interview answer**

A **Layer 2 switch** forwards frames within a LAN or VLAN using MAC addresses. A **Layer 3 switch** can perform Layer 2 switching and Layer 3 routing, using IP information to forward traffic between networks or VLANs. Layer 3 switching is commonly used for efficient inter-VLAN routing inside an enterprise network.

| Layer 2 switch | Layer 3 switch |
|---|---|
| Primarily operates at the Data Link layer | Operates at Data Link and Network layers |
| Uses MAC addresses for frame forwarding | Uses MAC addresses for switching and IP routes for routing |
| Forwards within a LAN / VLAN | Can route between VLANs / IP subnets |

**Quick recall:** Layer 2 = switching within a network; Layer 3 = switching plus routing capability.

## 1.6 What is routing, and how does a host choose the next hop?

**Interview answer**

**Routing** is the process of forwarding IP packets between networks. A host or router consults its routing table and selects the most specific matching route. If the route is on-link, the host sends directly to the destination host. If the route specifies a router, the host sends the local frame to that next-hop router while keeping the final destination IP in the packet. The **default gateway** is the next hop used by the default route when no more-specific route matches.

**Key details**

- Route lookup comes first. A host does not decide only by comparing its own IP address with the destination; it consults its routing table.
- The usual route-selection rule is **longest matching prefix**. Route preference or metrics can resolve ties between equally specific routes.
- For an **on-link route**, the host resolves the destination host's link-layer address and sends directly.
- For a **routed destination**, the host resolves the next-hop router's link-layer address and sends the frame to that router.
- The IP packet's destination remains the final host. The frame's destination on the first link may be the router.

| | Direct / on-link | Through a router |
|---|---|---|
| Selected route | Directly connected / on-link route | Route with a next-hop router |
| Local frame destination | Destination host's link-layer address | Next-hop router's link-layer address |
| IP packet destination | Final destination host | Final destination host |

A router chooses where to send a packet based on its destination IP address. The link-layer addresses are local to each link and are normally replaced when a router forwards the packet onto the next link. Source and destination IP addresses generally remain end-to-end unless a mechanism such as NAT modifies them.

**Quick recall:** the routing table decides; the frame targets the next hop; the IP packet targets the final host.

## 1.7 Why does a device need both a MAC address and an IP address?

**Interview answer**

An **IP address** provides logical addressing so packets can be routed across networks. A **MAC address** is used for local-link frame delivery to the next receiver. IP identifies the packet's destination across networks; MAC identifies the interface that should receive the frame on the current link.

- **Destination on the same local network:** the sender puts the destination host's MAC address in the frame.
- **Destination on another network:** the sender puts the default gateway's MAC address in the frame, while the IP packet retains the remote destination IP address.
- When a router forwards the packet, it removes the incoming link-layer frame and sends the IP packet in a new frame for the next link.

| IP address | MAC address |
|---|---|
| Network layer | Data-link layer |
| Logical addressing and routing | Local frame delivery |
| Used across IP networks | Used on the current local link |
| Generally remains end-to-end across routed hops | Replaced for each new routed link |

**Quick recall:** IP = destination across networks; MAC = next receiver on this link.

## 1.8 How does a switch learn and use MAC addresses?

**Interview answer**

A switch learns MAC addresses by inspecting the **source MAC address** of each incoming Ethernet frame and recording the address, incoming port, and VLAN in its MAC address table. It looks up the **destination MAC address** to decide where to forward the frame. Known unicast traffic goes to the mapped port; unknown unicast and broadcast traffic are flooded within the VLAN. Dynamic entries age out after inactivity.

**Learning and forwarding sequence**

1. A frame arrives on a switch port.
2. The switch learns the source MAC and associates it with the incoming port and VLAN.
3. It looks up the destination MAC.
4. It forwards a known unicast frame to the mapped port, or floods an unknown unicast / broadcast frame within the VLAN as appropriate.
5. It ages out dynamic entries after a period of inactivity.

If a known destination maps to the same port on which the frame arrived, the switch filters the frame. If the same source MAC is later seen on another port, the table can be updated to reflect its new location.

**Quick recall:** learn from the source MAC; forward using the destination MAC.

## 1.9 How does ARP resolve an IP address into a MAC address?

**Interview answer**

**Address Resolution Protocol (ARP)** resolves an IPv4 next-hop address to a link-layer address on the local network. The host checks its ARP cache. If there is no valid entry, it broadcasts an ARP Request; the device that owns the requested local IPv4 address normally replies with its MAC address. The sender caches the mapping and uses that MAC in the Ethernet frame.

**ARP flow**

1. **Cache lookup:** check for an existing IPv4-to-MAC mapping.
2. **ARP Request:** if needed, broadcast a request for the local next-hop IPv4 address.
3. **ARP Reply:** the device that owns the address returns its MAC address.
4. **Frame transmission:** cache the mapping and send the frame to that MAC address.

**Remote-network detail:** if the destination IP is on another network, the host does **not** ARP for the remote host's MAC. It ARPs for the default gateway's local IPv4 address and sends the frame to the gateway. The IP packet still contains the remote destination IP.

IPv6 does not use ARP; it uses **Neighbor Discovery**, based on ICMPv6, for address resolution and related local-link functions.

**Quick recall:** ARP resolves the local *next hop*, not an arbitrary remote IP address.

## 1.10 What is the purpose of Spanning Tree Protocol (STP)?

**Interview answer**

The **Spanning Tree Protocol (STP)** prevents Layer 2 loops in bridged Ethernet networks. Switches exchange control information, elect a root bridge, and determine which paths should forward traffic and which redundant paths should be blocked. If the active topology changes, STP can recalculate the topology and make an alternate path available.

Redundant switch links improve resilience, but an unmanaged Layer 2 loop can cause frames to circulate and be duplicated. STP creates a loop-free logical topology while retaining redundant links as potential alternatives. Failover is not necessarily interruption-free; convergence and impact depend on the STP version and network design.

**Scope:** STP prevents loops within relevant Layer 2 switching domains. It is not the mechanism for routing between geographically separate branch offices over a routed WAN.

**Quick recall:** STP = prevent Layer 2 loops while retaining path redundancy.

## 1.11 What is a Single Point of Failure (SPOF) in a network?

**Interview answer**

A **Single Point of Failure (SPOF)** is a component, link, service, or dependency whose failure makes a network service or critical network segment unavailable because there is no effective redundant component or alternate path.

**Examples**

- A single edge router or firewall through which all external traffic must pass.
- One core switch with no alternate switching path.
- One Internet or WAN uplink.
- One DNS service on which clients depend.
- A device whose only power source can fail.

**Reducing SPOFs:** use device redundancy, alternate network paths, and multiple independent service instances or locations. Watch for hidden shared dependencies: two devices connected to one power source or one upstream link may still leave a SPOF. Test failover regularly; redundant equipment is useful only if it can take over.

**Quick recall:** identify the single dependency whose failure breaks the service; add and test an independent alternative.

## 1.12 What is ALOHA in computer networks?

**Interview answer**

**ALOHA** is an early random-access protocol for sharing a common communication medium. Developed at the University of Hawaii in the 1970s, it allowed multiple devices to transmit without a central controller scheduling every transmission. If transmissions collide, the protocol needs a way to handle the collision and retry. ALOHA was an important early contribution to shared-medium communication methods.

**Quick recall:** ALOHA = shared medium + random access + collision handling.

---

# 2. IP addressing and network configuration

## 2.1 Compare IPv4 and IPv6

**Interview answer**

IPv4 and IPv6 provide logical addressing and routing for IP packets. **IPv4 uses 32-bit addresses**, while **IPv6 uses 128-bit addresses**, giving IPv6 a vastly larger address space. IPv6 has a fixed 40-byte base header, uses ICMPv6 Neighbor Discovery instead of ARP, has no broadcast, and handles fragmentation differently. Because IPv4 and IPv6 are distinct protocols, dual-stack operation is commonly used during migration.

| Feature | IPv4 | IPv6 |
|---|---|---|
| Address length | 32 bits | 128 bits |
| Notation | Dotted decimal, e.g. `192.168.1.10` | Colon-separated hexadecimal, e.g. `2001:db8::10` |
| Base header | Variable, 20–60 bytes | Fixed 40 bytes; optional features use extension headers |
| Local address resolution | ARP | Neighbor Discovery using ICMPv6 |
| Broadcast | Supported | No broadcast; multicast is used for group delivery |
| Router fragmentation | Routers may fragment packets | Routers do not fragment transit packets; source hosts handle fragmentation when needed |
| Address configuration | Manual or DHCP are common | SLAAC and DHCPv6 are supported |
| NAT for address conservation | Common | Normally not required for address conservation |

Additional points:

- IPv4 has about 4.3 billion possible addresses.
- IPv6 supports multicast and anycast; it does not use broadcast.
- IPv6's larger address space reduces the need for NAT purely to conserve addresses. Firewalls are still important.

**Quick recall:** IPv4 = 32-bit + ARP + broadcast; IPv6 = 128-bit + Neighbor Discovery + no broadcast.

## 2.2 Explain subnetting and solve these `/26` examples

**Interview answer**

**Subnetting** divides a larger IP network into smaller logical networks. Borrowing host bits increases the prefix length and creates more, smaller subnets. For a conventional IPv4 subnet, the network and broadcast addresses are excluded from the usable host range.

### Example A — Split `192.168.0.0/24` into four equal subnets

Borrowing two host bits creates `2² = 4` subnets. Each resulting `/26` subnet has six host bits, giving `2⁶ = 64` total addresses and **62 conventionally usable host addresses**. That is enough for 50 devices per department.

| Subnet | Network / CIDR | First usable | Last usable | Broadcast |
|---:|---|---|---|---|
| 1 | `192.168.0.0/26` | `192.168.0.1` | `192.168.0.62` | `192.168.0.63` |
| 2 | `192.168.0.64/26` | `192.168.0.65` | `192.168.0.126` | `192.168.0.127` |
| 3 | `192.168.0.128/26` | `192.168.0.129` | `192.168.0.190` | `192.168.0.191` |
| 4 | `192.168.0.192/26` | `192.168.0.193` | `192.168.0.254` | `192.168.0.255` |

Calculation:

- Original `/24` leaves 8 host bits.
- Borrow 2 bits: `2² = 4` subnets.
- Remaining host bits: `8 − 2 = 6`.
- Addresses per subnet: `2⁶ = 64`.
- Conventionally usable hosts: `64 − 2 = 62`.

### Example B — Find the subnet for `192.168.10.70/26`

- **Network address:** `192.168.10.64`
- **Broadcast address:** `192.168.10.127`
- **Usable host range:** `192.168.10.65`–`192.168.10.126`
- **Usable host count:** `62`

How to calculate it:

1. `/26` leaves 6 host bits.
2. The subnet mask is `255.255.255.192`.
3. Total addresses: `2⁶ = 64`.
4. The block size in the last octet is `256 − 192 = 64`. The ranges are `0–63`, `64–127`, `128–191`, and `192–255`.
5. Since `70` falls in `64–127`, the subnet is `192.168.10.64/26`.
6. The first address is the network address and the last is the broadcast address. The remaining 62 are conventionally usable by hosts.

**Quick recall:** `/26` → 6 host bits → 64 total addresses → 62 usable. `.70` belongs to the `.64–.127` block.

## 2.3 How does DHCP assign IP addresses?

**Interview answer**

The **Dynamic Host Configuration Protocol (DHCP)** automatically supplies network configuration to clients. In the common IPv4 exchange, the client discovers DHCP servers, receives an offer, requests an offered address, and receives an acknowledgment confirming the lease. The client can then configure its IP address, subnet mask, default gateway, DNS servers, and other supplied settings.

### DORA sequence

| Step | Message | What happens |
|---|---|---|
| 1 | **Discover** — `DHCPDISCOVER` | The client looks for DHCP servers. This is typically broadcast because the client may not yet have a usable IP address or know the server. |
| 2 | **Offer** — `DHCPOFFER` | A server proposes an IP address and may include configuration options and lease duration. |
| 3 | **Request** — `DHCPREQUEST` | The client selects an offer. During the initial exchange, this is commonly broadcast so the selected server is identified and other servers can withdraw their offers. |
| 4 | **Acknowledge** — `DHCPACK` | The selected server confirms the lease and configuration. The client configures the address and normally attempts renewal before the lease expires. |

DHCP server uses UDP port `67`; clients use UDP port `68`. The address is leased, not assigned permanently.

**Quick recall:** DORA = Discover → Offer → Request → Acknowledge; UDP `67` server / `68` client.

## 2.4 Differentiate NAT and PAT. How can many devices share one public IP?

**Interview answer**

**Network Address Translation (NAT)** changes IP addresses in packets as they pass between networks. **Port Address Translation (PAT)** is a form of NAT that also translates transport-layer port numbers, allowing many private devices and flows to share one public IPv4 address. The gateway records each mapping so returning traffic can be delivered to the correct internal device.

### How PAT works

1. An internal device sends a packet with a private source IP address and source port.
2. The NAT gateway replaces the private source IP with its public IP and selects a translated source port.
3. The gateway records the mapping in a translation table.
4. A reply arrives at the public IP and translated port.
5. The gateway finds the mapping, restores the internal destination IP and port, and forwards the packet to the correct device.

| NAT | PAT |
|---|---|
| General technique for translating IP addresses | NAT variant that also translates port numbers |
| Can map addresses between private and public address spaces | Commonly allows many private devices to share one public IPv4 address |
| Does not inherently mean many-to-one sharing | Distinguishes concurrent flows using transport ports and mapping state |

The common home/office setup in which many devices share one public IPv4 address is specifically **PAT** (also called NAPT or NAT overload). NAT/PAT conserves public IPv4 addresses, but it is **not a replacement for a firewall**. A firewall applies explicit traffic-control policy and may perform additional inspection.

**Quick recall:** NAT changes addresses; PAT changes addresses plus ports, enabling many-to-one sharing.

---

# 3. Transport layer

## 3.1 Differentiate TCP and UDP

**Interview answer**

**TCP** is connection-oriented and provides a reliable, in-order byte stream, with acknowledgements, retransmissions, flow control, and congestion control. **UDP** is connectionless and sends independent datagrams without built-in delivery, ordering, retransmission, flow-control, or congestion-control guarantees. TCP fits applications that need dependable ordered data; UDP fits applications that value independent messages or timely delivery and can tolerate loss or implement their own reliability.

| Basis | TCP | UDP |
|---|---|---|
| Connection model | Connection-oriented; establishes a connection before data transfer | Connectionless; sends datagrams without establishing a transport connection |
| Data model | Ordered byte stream; application message boundaries are not preserved | Independent datagrams; message boundaries are preserved |
| Reliability / order | Mechanisms for reliable, in-order byte delivery | No built-in delivery or ordering guarantee |
| Loss recovery | Retransmits data when loss is detected | No built-in retransmission |
| Flow control | Yes | Not built in |
| Congestion control | Yes | Not built in |
| Header size | Variable; minimum 20 bytes | Fixed 8 bytes |

**Choosing between them**

- TCP examples: file transfer, remote login, email transport, and many web applications.
- UDP examples: some DNS exchanges, voice/video traffic, and online gaming.
- Both use checksums for error detection. UDP checksum behavior differs by IP version: it is optional in IPv4 and required in IPv6.
- UDP does not automatically mean lower latency. It avoids TCP's connection setup and built-in retransmission/in-order delivery behavior, but actual latency depends on network and application design.

**Quick recall:** TCP = reliable ordered byte stream + flow/congestion control. UDP = independent datagrams + minimal built-in guarantees.

## 3.2 What happens during the TCP three-way handshake, and why are there three messages?

**Interview answer**

The TCP three-way handshake establishes connection state, exchanges and acknowledges each endpoint's initial sequence number, and confirms communication in both directions. The sequence is **SYN → SYN-ACK → ACK**. The final ACK matters because the server must know that the client received the server's SYN and sequence number before the connection is considered established.

```text
Client                              Server
  | -------- SYN -------------------> |
  | <----- SYN + ACK ---------------- |
  | -------- ACK -------------------> |
  |                                   |
  |        Connection established     |
```

- **SYN:** the active opener sends its initial sequence number.
- **SYN-ACK:** the other endpoint acknowledges the client's SYN and sends its own SYN with its initial sequence number.
- **ACK:** the active opener acknowledges the server's SYN, confirming receipt of the server's sequence information.

Each endpoint chooses its own initial sequence number; they are not the same. After sending SYN-ACK, the server knows the client's SYN reached it, but it does not yet know whether the client received the server's SYN and sequence number. The third message confirms that receipt. The exchange also helps TCP distinguish a current connection attempt from delayed or duplicate segments from an earlier attempt.

**Quick recall:** SYN asks; SYN-ACK acknowledges and synchronizes; ACK confirms the server's SYN was received.

## 3.3 How does TCP provide reliable and ordered data delivery?

**Interview answer**

TCP numbers bytes in the stream using sequence numbers. The receiver acknowledges received bytes, detects gaps and corrupted segments, and the sender retransmits data that is not acknowledged. Out-of-order data can be buffered until missing earlier bytes arrive; TCP delivers the byte stream to the application in sequence order.

**Mechanisms**

1. **Sequence numbers:** identify each byte's position, allowing the receiver to detect missing ranges and duplicates.
2. **Acknowledgments:** the receiver acknowledges the next byte it expects. A cumulative ACK confirms receipt of all preceding bytes.
3. **Retransmission:** the sender infers loss when an acknowledgment does not arrive before the retransmission timeout or when duplicate-ACK patterns indicate a gap, then retransmits missing or unacknowledged data.
4. **Buffering and ordering:** data received beyond a gap may be buffered. The application receives only the contiguous byte stream in order.
5. **Checksum:** a segment that fails checksum validation is discarded. The missing acknowledgment can lead to retransmission.
6. **Duplicate detection:** sequence numbers let the receiver recognize retransmitted or duplicate data so the same bytes are not delivered twice.
7. **Selective Acknowledgment (SACK):** when supported by both endpoints, it can report received noncontiguous byte ranges in addition to cumulative acknowledgment.

**Do not confuse these controls**

- **Reliability:** sequence numbers, acknowledgments, checksums, buffering, and retransmission help deliver the correct bytes in order.
- **Flow control:** the receiver-advertised window limits unacknowledged data in flight so the sender does not overrun the receiver's buffer.
- **Congestion control:** adjusts sending behavior in response to perceived network congestion.

**Quick recall:** sequence → acknowledge → detect loss → retransmit → buffer/reorder. Flow control protects the receiver; congestion control responds to the network.

## 3.4 How do ports and sockets allow multiple applications to use the same IP address?

**Interview answer**

An IP address gets a packet to the correct host or interface, but it does not identify the receiving application. The transport protocol and destination port let the operating system deliver TCP or UDP data to the appropriate application endpoint. A **socket** is the operating-system communication endpoint used by an application. Different protocol-and-port combinations allow multiple services to share one IP address, while TCP connection identifiers allow many clients to connect to the same listening service.

**Key concepts**

- **IP address:** identifies the destination host or interface for IP routing.
- **Port:** identifies a transport-layer service endpoint on that host. TCP port `443` and UDP port `443` are distinct because they use different transport protocols.
- **Socket:** the operating-system abstraction an application uses to send or receive data.
- **Demultiplexing:** the OS examines the transport protocol and destination port and delivers data to the matching socket.

Examples:

- Web service: TCP `443`.
- Remote-access service: TCP `22`.
- DNS: port `53` over UDP, TCP, or both.

Two applications generally cannot both exclusively bind the same local IP address, transport protocol, and port simultaneously. Operating systems may support controlled sharing, but the behavior is implementation-specific.

A TCP connection is normally identified by a **five-tuple**:

`(protocol, source IP, source port, destination IP, destination port)`

This allows multiple simultaneous client connections to reach the same server IP and listening port. The server has a listening socket, and each accepted connection has its own connected socket and communication state.

**Quick recall:** IP gets data to the host; protocol + port gets it to the service; socket is the application's communication endpoint. TCP connections are distinguished by the five-tuple.

---

# 4. DNS, HTTPS, and browser networking

## 4.1 What is DNS, and how does name resolution work?

**Interview answer**

The **Domain Name System (DNS)** is a distributed naming system that translates domain names into records such as IP addresses. A client asks a recursive DNS resolver for the record associated with a domain name, commonly an **A** record for IPv4 or an **AAAA** record for IPv6. The resolver checks its cache first. On a cache miss, it follows DNS delegation through root servers, the relevant top-level-domain (TLD) servers, and the domain's authoritative name servers. It returns the result and caches eligible data according to its TTL.

### Resolution flow

```text
Application / OS
      |
      v
Recursive resolver -- cache hit? --> Return cached answer
      |
      | cache miss
      v
Root DNS server
      |
      v
TLD DNS server (for example, .com)
      |
      v
Authoritative name server
      |
      v
DNS answer --> Resolver cache --> Client
```

| Component | Responsibility |
|---|---|
| Recursive resolver | Performs lookup on the client's behalf; commonly provided by an organization, ISP, router, or public DNS provider |
| Root server | Refers the resolver to the appropriate TLD servers |
| TLD server | Refers the resolver to the domain's authoritative name servers |
| Authoritative server | Supplies the domain's DNS data, such as A, AAAA, or CNAME records |

**Important records and terms**

- **A:** IPv4 address.
- **AAAA:** IPv6 address.
- **CNAME:** alias to another name; the resolver follows the target as needed.
- **TTL:** determines how long cacheable DNS data can be retained.
- **Transport:** traditional DNS commonly uses UDP port `53`. TCP port `53` is also used when needed, including zone transfers and responses that cannot be handled over UDP.

The application, operating system, or resolver may already have a usable cached answer; in that case, the full external lookup is unnecessary. A service may be reachable by IP address but fail by hostname because of DNS configuration, stale records, or resolution problems.

**Quick recall:** cache → root → TLD → authoritative → answer/cache. A = IPv4, AAAA = IPv6, CNAME = alias, TTL = cache lifetime.

## 4.2 What is HTTPS, and how does TLS secure communication?

**Interview answer**

**HTTPS is HTTP carried over Transport Layer Security (TLS).** TLS authenticates the server, establishes shared session keys, encrypts HTTP data, and detects tampering in transit. During the TLS handshake, the browser validates the server's certificate. The browser and server then derive shared symmetric keys to protect requests and responses.

### Simplified connection and security flow

1. **Establish transport:** HTTP/1.1 and HTTP/2 commonly use TCP. HTTP/3 uses QUIC over UDP and incorporates TLS handshake functionality.
2. **Present certificate:** the server sends a certificate containing its public key and identity information.
3. **Validate identity:** the browser checks that the certificate chains to a trusted certificate authority, is valid for the requested hostname, and is within its validity period.
4. **Prove private-key possession:** the server proves it possesses the private key corresponding to the certificate as part of the handshake.
5. **Agree on keys:** the peers negotiate TLS parameters and perform key agreement. They derive shared session keys rather than sending the final keys directly over the network.
6. **Protect HTTP data:** symmetric cryptography protects requests and responses. Encryption provides confidentiality; authenticated encryption or equivalent integrity protection detects alteration, injection, or forged records.

Ephemeral key exchange can provide **forward secrecy**: compromise of the server's long-term private key does not normally reveal past sessions.

### Certificates and Certificate Authorities

A **digital certificate** binds an entity's identity to a public key. A **Certificate Authority (CA)** is a trusted organization that validates certificate requests according to its rules and issues certificates. During TLS, a client can validate the server's certificate and use the associated public-key information as part of establishing trust and a secure connection.

Common uses include website/service authentication for TLS, email protection such as S/MIME, and code signing.

### SSL vs TLS; what HTTPS does not guarantee

- **SSL is the predecessor of TLS and is obsolete.** Modern systems should use TLS rather than SSL.
- TLS protects data against unauthorized reading and tampering while it is in transit.
- HTTPS protects data in transit between the browser and the authenticated server endpoint. It does not prove that the website operator is honest, that the site has no vulnerabilities, or that data remains protected after the server receives it.
- TLS client-certificate authentication is possible, but is not normally used for standard web browsing.

**Quick recall:** HTTPS = HTTP + TLS. Certificate validation authenticates the server; key agreement derives session keys; symmetric cryptography protects traffic.

## 4.3 What happens after entering a URL in a browser?

**Interview answer**

The browser parses the URL, checks caches and reusable connections, resolves the hostname if necessary, routes traffic toward the selected server, establishes transport and TLS when required, sends an HTTP request, receives a response, fetches referenced resources, and renders the page. Caching, connection reuse, HTTP/2, and HTTP/3 can cause steps to be skipped, reused, or performed concurrently.

### End-to-end flow

```text
URL entered
   ↓
Parse URL and check local/browser caches
   ↓
Resolve hostname (DNS), if needed
   ↓
Routing + local link-layer delivery
   ↓
Transport connection (TCP or QUIC)
   ↓
TLS handshake, for HTTPS
   ↓
Send HTTP request
   ↓
Receive response and referenced resources
   ↓
Parse HTML, apply CSS, run JavaScript, layout and paint
```

### Step-by-step

**1. Parse the URL and check local state**

The browser separates the scheme, hostname, optional port, path, query, and fragment. The fragment is normally handled locally and is not sent in the HTTP request. Before making network requests, the browser may use cached HTTP responses, cached DNS records, service-worker-controlled responses, or an existing reusable connection. Cache rules determine whether a response can be reused or must be revalidated.

**2. Resolve and route**

If needed, DNS obtains one or more IP addresses. The selected address may belong to the origin server, a CDN, or another intermediary. The host consults its routing table to choose a next hop, commonly the default gateway for off-network destinations. On Ethernet or Wi-Fi, it resolves the next hop's link-layer address when needed. Routers forward packets toward the destination; NAT may occur at a network boundary but is not required for every connection.

**3. Establish transport, secure it, and send HTTP**

- HTTP/1.1 and HTTP/2 commonly use TCP.
- HTTP/3 uses QUIC over UDP and incorporates transport security.
- HTTPS uses TLS to authenticate the server and negotiate encryption keys.
- The HTTP request contains a method, target path, headers, applicable cookies, and an optional body.
- A permitted existing connection may be reused rather than creating a new one.

**4. Process the response and render**

A CDN, reverse proxy, load balancer, application server, cache, or database may participate in handling the request. The response includes an HTTP status code, headers, and a body. When HTML arrives, the browser parses it and discovers stylesheets, scripts, images, fonts, and other resources. It fetches resources as needed, applies CSS, runs JavaScript, calculates layout, paints, and displays the page. Loading and rendering can overlap; later scripts or responses can update the page after its initial display.

**Quick recall:** parse → cache → DNS → route → TCP/QUIC → TLS → HTTP → response/resources → render. Caching and connection reuse can skip work.

---

# 5. Packet delivery and troubleshooting

## 5.1 How does traceroute discover the path followed by a packet?

**Interview answer**

Traceroute sends probe packets with progressively increasing IPv4 **TTL** values or IPv6 **Hop Limits**. Each router decrements the value while forwarding. When it expires, the router normally drops the probe and returns an ICMP **Time Exceeded** message. Traceroute uses the reply's source address to identify the responding hop and measures round-trip time. It repeats with larger values until the destination responds or the maximum hop count is reached.

**How it works**

1. Send a probe with TTL/Hop Limit `1`. The first router normally expires it and may return ICMP Time Exceeded.
2. Send another probe with value `2`. The first router forwards it; the second router normally expires it.
3. Continue with `3`, `4`, and higher values to reveal successive **responding** hops.
4. The source address of each ICMP reply is shown as the hop address. The measured delay is an approximate round-trip time.

The destination response depends on probe type: traditional UDP traceroute commonly receives ICMP Port Unreachable; ICMP Echo probes can receive Echo Reply; TCP-based probes may receive a TCP response. Networks and firewalls may handle them differently.

**Limitations**

- A timeout or `*` means no expected reply arrived in time; it does **not** prove the router or path is down.
- A router may suppress or rate-limit ICMP Time Exceeded messages, or a firewall may filter probes or replies.
- Traceroute shows devices that respond to its probes, not necessarily every forwarding device.
- The return path for ICMP replies may differ from the forward path taken by the probes.

**Quick recall:** increase TTL/Hop Limit one step at a time; expired probes reveal responding hops through ICMP Time Exceeded. A missing reply is inconclusive.

## 5.2 What happens when an IP packet is larger than the network MTU?

**Interview answer**

The **Maximum Transmission Unit (MTU)** is the largest IP packet a link can carry without fragmentation. If a packet is too large for the next link, IPv4 may fragment it when fragmentation is allowed; if the Don't Fragment (DF) flag is set, the router drops it and typically returns an ICMP fragmentation-needed message. IPv6 routers never fragment transit packets: they drop an oversized packet and send ICMPv6 Packet Too Big. The sender then needs to reduce packet size, commonly through Path MTU Discovery and a suitable TCP MSS.

| | IPv4 | IPv6 |
|---|---|---|
| Oversized transit packet | A source or router may fragment it if DF is not set | A router does not fragment it |
| If router cannot forward it as-is | With DF set, it drops it and typically sends ICMP Destination Unreachable with a fragmentation-needed indication | It drops it and sends ICMPv6 Packet Too Big |
| Who can fragment? | Source or router, when permitted | Source only; routers do not fragment transit packets |
| Reassembly | Destination host | Destination host, if source fragmentation was used |

**Important details**

- Links along a path may have different MTUs, so a packet that fits one link may be too large for a later link.
- IPv4 fragments are forwarded independently and reassembled by the destination. Losing any fragment prevents reassembly of the original packet.
- IPv6 source fragmentation uses an IPv6 Fragment extension header; routers do not perform transit fragmentation.
- **Path MTU Discovery (PMTUD)** helps the sender determine the largest packet that can traverse the path, using ICMP or ICMPv6 too-large notifications.
- TCP selects a **Maximum Segment Size (MSS)** intended to keep segments within the expected path MTU.

**Quick recall:** IPv4 may fragment unless DF is set. IPv6 routers never fragment; they send Packet Too Big so the source can send smaller packets.

## 5.3 Wi-Fi is connected, but websites do not open. How would you troubleshoot it?

**Interview answer**

I would troubleshoot from the device outward and use each test to isolate the failing layer. First, confirm the Wi-Fi association and check whether other devices on the same network can browse. Then inspect the computer's IP address, subnet mask, default gateway, and DNS settings. Test the local gateway, then a known public IP address, and finally DNS resolution. If those work, investigate web-specific causes such as a captive portal, proxy, VPN, firewall, endpoint-security policy, or browser settings. If multiple devices are affected, focus on the access point, router/firewall, WAN, DNS service, or ISP rather than only the computer.

### Troubleshooting sequence

| Step | Test | What the result suggests |
|---|---|---|
| 1. Scope the issue | Confirm the correct SSID, signal, and Wi-Fi association. Check another device on the same Wi-Fi. | One device failing suggests a device-specific issue. Multiple devices failing suggests shared network or upstream infrastructure. |
| 2. Check IP configuration | Inspect IP address, subnet/prefix, default gateway, and DNS servers. | An IPv4 `169.254.x.x` address commonly means DHCP did not provide an address. Missing/incorrect address or gateway points to DHCP or local configuration. |
| 3. Test the gateway | Test reachability to the default gateway. | Failure suggests wireless-link, addressing, DHCP, access-point, router, isolation, or local-filtering issues. A failed ping alone is not conclusive because ICMP may be blocked. |
| 4. Test public IP connectivity | Try a known public IP address. | Success suggests basic routing beyond the local network is working. Failure points toward router/firewall, WAN, upstream routing, or ISP. |
| 5. Test DNS | Resolve a domain name and check the configured DNS service. | Public IP works but names fail: investigate DNS settings, reachability, filtering, or service outage. Use another resolver only if policy permits. |
| 6. Check web-specific causes | Try another browser/application; inspect captive portal, proxy, VPN, firewall, endpoint security, extensions, and browser settings. | If one browser fails, investigate that browser. If all applications fail despite network tests passing, inspect system-wide proxy, VPN, security, or policy controls. |

**Fault-isolation shortcuts**

- **Only one device fails:** start with its IP configuration, security controls, VPN/proxy, and applications.
- **Several devices fail:** start with the access point, router/firewall, WAN link, DNS service, or ISP.
- **Gateway unreachable:** focus on the local network.
- **Gateway reachable, public IP fails:** focus on Internet routing/WAN/upstream.
- **Public IP works, DNS fails:** focus on DNS.
- **IP and DNS work, websites fail:** focus on captive portal, proxy/VPN, firewall/security policy, or browser.

**Quick recall:** Wi-Fi association → IP config → gateway → public IP → DNS → browser/proxy/VPN/security. Test in this order to isolate the layer.

---

# 6. Network security

## 6.1 What is a VPN, and how does it secure communication over an insecure network?

**Interview answer**

A **Virtual Private Network (VPN)** creates a protected communication tunnel over a public or otherwise untrusted network. It uses encryption to protect traffic carried through the tunnel, helping preserve confidentiality and integrity while a user or site communicates with a private network. The public network still carries the traffic, but the VPN protects the traffic inside the tunnel. The exact traffic covered depends on the VPN configuration.

**Quick recall:** VPN = protected tunnel across an untrusted network.

## 6.2 Differentiate authentication and authorization. What is least privilege?

**Interview answer**

**Authentication** verifies who a user or device is. **Authorization** determines what that authenticated identity is allowed to access or do. The **Principle of Least Privilege (PoLP)** means giving each user, application, or system only the permissions required to perform its essential tasks—and no more.

| Authentication | Authorization |
|---|---|
| Verifies identity | Checks permissions |
| Often uses passwords, certificates, or other credentials | Uses roles, policies, privileges, or access-control rules |
| Establishes who is making the request | Determines which actions are permitted |

Least privilege reduces the impact of mistakes or compromised accounts by limiting unnecessary access to systems and data. For example, a service or user should be able to reach only the network resources required for its function.

**Quick recall:** AuthN = identity; AuthZ = permissions; least privilege = minimum required access.

## 6.3 Explain defense in depth

**Interview answer**

**Defense in depth** is a security strategy that uses multiple, complementary layers of controls. If one control fails or is bypassed, other controls still provide protection. In network security, layers may include firewalls, access controls, segmentation, encryption, intrusion detection and prevention, and regular security reviews.

**Quick recall:** do not rely on one security control; layer complementary protections.

## 6.4 What is encryption? Compare symmetric and asymmetric cryptography

**Interview answer**

**Encryption** transforms readable plaintext into ciphertext using a cryptographic algorithm and key. The ciphertext is intended to be understandable only to parties with the appropriate decryption capability. **Symmetric encryption** uses the same secret key to encrypt and decrypt data. **Asymmetric cryptography** uses a related public/private key pair. Symmetric encryption is generally faster and suited to bulk data; asymmetric cryptography supports identity, digital signatures, and key establishment, but its operations are generally more computationally expensive.

**Core terms**

- **Plaintext:** original readable data.
- **Ciphertext:** encrypted data.
- **Encryption key:** keying material used by the encryption process.
- **Decryption:** recovering the original data using the appropriate key.

| Symmetric | Asymmetric |
|---|---|
| One shared secret key | Public/private key pair |
| Efficient for encrypting large amounts of data | Useful for identity, signatures, and establishing shared secrets |
| Secure key distribution is an important challenge | Public key can be shared; private key must be protected |

Do not say asymmetric cryptography is simply “more secure.” The approaches solve different problems and are commonly used together in secure protocols.

**Quick recall:** symmetric = shared secret and fast bulk encryption; asymmetric = public/private key pair and identity/key-establishment uses.

## 6.5 Differentiate IDS and IPS

**Interview answer**

An **Intrusion Detection System (IDS)** monitors network traffic or system events for suspicious activity and alerts administrators. An **Intrusion Prevention System (IPS)** can detect suspicious activity and also take action—such as blocking or modifying traffic—to prevent or limit it.

| IDS | IPS |
|---|---|
| Detects and alerts | Detects and can actively block or prevent |
| Often deployed for monitoring and visibility | Often placed where it can inspect and affect traffic |

**Quick recall:** IDS = detect and alert; IPS = detect and take preventive action.

## 6.6 What is a DDoS attack, and how can it be mitigated?

**Interview answer**

A **Distributed Denial of Service (DDoS)** attack attempts to make a service unavailable by overwhelming it with traffic or requests from multiple sources. Mitigation can include upstream traffic filtering, rate limiting, anomaly detection, load balancing, caching, dedicated DDoS protection services, and sufficient network and service capacity.

**Mitigation themes**

- Identify and filter abnormal traffic.
- Apply rate limits and suitable traffic-management policies.
- Use load balancing and caching where appropriate.
- Use an upstream or dedicated DDoS protection service.
- Plan capacity and incident response for traffic spikes.

### System-design answer: layer the protection

The key principle is to filter traffic as far upstream as possible. If a volumetric attack saturates the organization's Internet link, an on-premises firewall cannot recover the bandwidth; ISP, cloud, or dedicated scrubbing protection is needed before traffic reaches that link. A CDN, reverse proxy, or distributed edge can absorb and filter traffic, while origin access should be restricted to prevent bypass. Rate limits, connection controls, a WAF, and bot management help protect application resources.

| Layer | Controls | Purpose |
|---|---|---|
| Upstream | ISP, cloud, or dedicated traffic-scrubbing service | Filter volumetric attack traffic before it saturates the Internet connection |
| Edge | DDoS-protection provider, CDN, reverse proxy, or Anycast-based edge | Distribute public traffic and forward permitted requests toward protected origins |
| Origin protection | Restrict direct origin access to intended entry points and necessary sources/paths | Prevent attackers from bypassing the protected edge |
| Network / connection | Suitable connection controls, rate limits, network ACLs, and source-address validation where within organizational/provider control | Protect connection state and reduce unwanted or spoofed traffic |
| Application | WAF, bot management, request validation, and endpoint-specific rate limits | Detect abusive automation and suspicious or expensive HTTP(S) request patterns |
| Resilience | Redundant Internet connectivity, load balancing, service capacity, and protected/redundant authoritative DNS | Reduce avoidable single points of failure |
| Operations | Monitor traffic and service health; maintain and test a DDoS runbook | Detect attacks, coordinate mitigation, communicate, and recover |

Monitor bandwidth, traffic flows, connection counts, request rates, latency, error rates, and resource utilization. The runbook should define detection thresholds, decision ownership, escalation paths, provider contacts, mitigation actions, communications, and recovery steps. Test it regularly. Rate limits and application policies must be tuned carefully so legitimate traffic is not unnecessarily blocked during traffic spikes.

**Quick recall:** DDoS = distributed traffic overload. Filter upstream → absorb at the edge → protect the origin → rate-limit/app-filter → add redundancy → monitor and rehearse. An on-premises firewall cannot fix an Internet link that is already saturated.

## 6.7 What are best practices for securing a wireless network?

**Interview answer**

Secure a wireless network by using strong modern Wi-Fi encryption such as WPA2 or WPA3, setting strong unique credentials, keeping access-point firmware updated, separating guest devices from internal systems, and monitoring for suspicious activity. Network segmentation and access controls reduce the impact of an unauthorized or compromised device.

**Practical checklist**

- Use WPA2-AES or WPA3, as supported by the environment.
- Use strong, unique Wi-Fi credentials.
- Update access-point firmware regularly.
- Keep guest devices on a separate guest network.
- Monitor network activity and apply appropriate detection and prevention controls.

Hiding an SSID or using MAC filtering should not be presented as strong security controls.

**Quick recall:** strong encryption + strong credentials + patching + guest isolation + monitoring.

## 6.8 What is Network Access Control (NAC)?

**Interview answer**

**Network Access Control (NAC)** enforces policies that determine which users and devices can connect to network resources. It can authenticate users or devices and check device compliance before allowing access. Common building blocks include 802.1X, NAC policy systems, endpoint security checks, and network segmentation using VLANs.

- **802.1X:** port-based network access authentication.
- **NAC systems:** enforce access policies and assess device compliance.
- **Endpoint security:** checks security posture, such as antivirus and firewall requirements.
- **VLANs / segmentation:** isolate traffic according to security requirements.

**Quick recall:** NAC = decide who and what may connect, based on identity and device-policy compliance.

## 6.9 Differentiate vulnerability assessment and penetration testing

**Interview answer**

A **vulnerability assessment** identifies and evaluates known weaknesses, vulnerabilities, and misconfigurations in systems or networks. A **penetration test** uses an authorized, controlled simulation of attacks to evaluate whether weaknesses can be exploited and how effective the security controls are. Both help an organization understand and reduce security risk.

| Vulnerability assessment | Penetration testing |
|---|---|
| Finds and prioritizes potential weaknesses | Tests the practical exploitability and impact of weaknesses |
| Often uses automated scanning plus analysis | Uses controlled testing and human analysis |
| Broad view of known vulnerabilities and misconfigurations | Demonstrates how weaknesses may be combined or exploited |

**Quick recall:** assessment = find weaknesses; penetration test = safely test what those weaknesses could allow.

## 6.10 What are common network and application threats, and how can they be mitigated?

**Interview answer**

Common threats include denial of service, man-in-the-middle attacks, malware, phishing, and web-application vulnerabilities such as SQL injection and cross-site scripting (XSS). Mitigations include traffic filtering and rate limiting, TLS and certificate validation, endpoint protection and patching, user awareness and multi-factor authentication, and secure coding with input validation and security testing.

| Threat | High-level description | Mitigation themes |
|---|---|---|
| DoS / DDoS | Attempts to make a service unavailable through excessive traffic or requests | Filtering, rate limiting, DDoS protection, capacity planning |
| Man-in-the-Middle (MitM) | Intercepts or alters communication between parties | TLS, certificate validation, secure communication channels |
| Malware | Malicious software compromises a device or system | Endpoint protection, patching, user education |
| Phishing | Tricks users into revealing information or taking unsafe actions | Awareness training, email filtering, MFA |
| SQL injection | Exploits unsafe handling of database input | Parameterized queries, input handling, secure coding, testing |
| Cross-site scripting (XSS) | Causes untrusted script to execute in a user's browser | Context-aware output encoding, input handling, secure coding, testing |

SQL injection and XSS are web-application vulnerabilities, while DoS/DDoS and MitM describe other kinds of threats. They can all affect networked services, but they are not all attacks at the same network layer.

**Quick recall:** map each threat to a control that directly addresses its failure mode; distinguish network threats from web-application vulnerabilities.

---

# 7. Architecture and system-design scenarios

## 7.1 How would you connect multiple branch offices securely and reliably?

**Interview answer**

Give each branch a separate, non-overlapping IP subnet so addressing and routing remain manageable. Connect the sites through a suitable secure WAN or VPN architecture, provide redundant network devices and links for critical paths, and monitor and test failover. Use VLANs and STP within local Layer 2 switching domains to control segmentation and prevent Ethernet loops; use routing to connect distinct IP networks and branch sites.

**Design outline**

1. **Addressing:** allocate a distinct subnet to each branch. The source example uses `192.168.1.0/24`, `192.168.2.0/24`, and `192.168.3.0/24` for three branches.
2. **Inter-site connectivity:** use a secure WAN/VPN design appropriate to the organization.
3. **Routing:** route traffic between branch subnets; maintain clear routing and failover behavior.
4. **Local Layer 2 resilience:** use STP where redundant Ethernet switching paths could create Layer 2 loops.
5. **Availability:** add independent routers, links, power, and critical service instances where needed to remove SPOFs.
6. **Security:** apply access controls, segmentation, encryption, and monitoring.
7. **Testing:** validate routing, security policy, and failover instead of assuming redundancy works.

**Quick recall:** separate subnets + secure inter-site connectivity + routing + local STP + independent redundancy + tested failover.

## 7.2 How would you respond to a suspected network security breach?

**Interview answer**

I would follow the organization's incident-response plan: validate and triage the alert, contain the threat, preserve evidence and determine scope, eradicate the cause, recover services safely, monitor for recurrence, meet communication obligations, and conduct a post-incident review.

**Response lifecycle**

1. **Validate and triage:** correlate alerts, logs, endpoint findings, and network activity. Confirm whether it is an incident, assess severity, identify affected systems/accounts/network segments, and activate the coordinated response process.
2. **Contain:** limit further access, lateral movement, and damage while minimizing disruption and avoiding unnecessary evidence loss. Depending on the incident, isolate affected hosts or segments, block known malicious traffic, and restrict compromised accounts or access paths.
3. **Preserve evidence and determine scope:** retain relevant logs, alerts, timestamps, packet captures, volatile data, and forensic images under approved procedures. Where feasible, collect volatile information before rebooting or rebuilding. Investigate the entry point, affected assets/accounts, privilege changes, persistence, lateral movement, and possible data access or exfiltration.
4. **Eradicate:** remove malicious artifacts and persistence, revoke unauthorized access, patch exploited weaknesses, correct unsafe configurations, and rotate compromised credentials or secrets.
5. **Recover and monitor:** restore from known-good sources or rebuild as needed. Validate integrity and security configuration, reconnect services in a controlled way, and increase monitoring of authentication, endpoint telemetry, network traffic, logs, and indicators of compromise.
6. **Communicate and learn:** follow escalation procedures and involve appropriate technical, management, legal, and communications stakeholders. Handle external notifications, regulatory reporting, customer communication, and law-enforcement involvement according to obligations and policy. Review the timeline, impact, decisions, and root cause; improve detection, segmentation, access controls, backups, patching, and response procedures.

**Quick recall:** validate → contain → preserve/investigate → eradicate → recover/monitor → communicate/review. Contain the threat, but preserve evidence and follow the incident-response plan.


---

# 8. Rapid revision

## 8.1 One-line recall sheet

| Topic | Recall this |
|---|---|
| OSI | Seven layers separate network responsibilities: Application to Physical |
| TCP/IP | Common four-layer Internet protocol model |
| Encapsulation | Add layer-specific control information as data moves down the sender stack |
| Hub / switch / router | Repeat signals / forward by MAC / route by IP |
| Layer 2 vs Layer 3 switch | MAC switching / MAC switching plus IP routing |
| Routing | Routing-table lookup selects the most specific route and next hop |
| IP vs MAC | IP = logical destination across networks; MAC = receiver on current link |
| MAC learning | Learn source MAC; forward using destination MAC |
| ARP | Resolve local IPv4 next hop to MAC; IPv6 uses Neighbor Discovery |
| STP | Prevent Layer 2 switching loops |
| SPOF | One dependency whose failure interrupts a required service |
| ALOHA | Shared medium + random access + collision handling |
| IPv4 / IPv6 | 32-bit / 128-bit addressing; IPv6 has no broadcast and uses Neighbor Discovery |
| Subnetting | `/26` = 6 host bits, 64 total addresses, 62 conventionally usable |
| DHCP | DORA = Discover, Offer, Request, Acknowledge; UDP 67 server / 68 client |
| NAT / PAT | Address translation / address-and-port translation |
| TCP / UDP | Reliable ordered byte stream / independent datagrams without built-in delivery guarantees |
| TCP handshake | SYN → SYN-ACK → ACK |
| TCP reliability | Sequence numbers, ACKs, checksums, buffering, retransmission; distinguish flow from congestion control |
| Ports / sockets | IP identifies host; protocol + port identifies service; socket is application endpoint |
| DNS | Cache, root, TLD, authoritative; A / AAAA / CNAME and TTL |
| HTTPS | HTTP over TLS; validate certificate, derive keys, protect traffic |
| URL lifecycle | Parse/cache → DNS → route → transport/TLS → HTTP → response/resources → render |
| Traceroute | Increase TTL/Hop Limit; expired probes can trigger ICMP Time Exceeded |
| MTU | IPv4 may fragment; IPv6 routers do not fragment transit packets |
| Wi-Fi troubleshooting | IP → gateway → public IP → DNS → browser/proxy/VPN/security |
| VPN | Protected tunnel across an untrusted network |
| AuthN / AuthZ | Identity / permissions |
| Least privilege | Minimum access required for the task |
| Defense in depth | Multiple complementary security controls |
| Symmetric / asymmetric | Shared secret key / public-private key pair |
| IDS / IPS | Detect and alert / detect and prevent |
| DDoS defence | Upstream filtering, edge protection, origin controls, application limits, resilience, monitoring |
| Wireless security | WPA2-AES/WPA3, strong credentials, patching, guest isolation, monitoring |
| NAC | Enforce which users/devices may connect |
| Vulnerability assessment / penetration test | Find weaknesses / test exploitability under authorisation |
| Incident response | Validate → contain → preserve/investigate → eradicate → recover/monitor → review |

## 8.2 Numbers and protocol facts

| Item | Value / sequence |
|---|---|
| OSI layers | 7: Application, Presentation, Session, Transport, Network, Data Link, Physical |
| Common TCP/IP model | 4 layers: Application, Transport, Internet, Link |
| IPv4 address | 32 bits |
| IPv6 address | 128 bits |
| IPv4 header | 20–60 bytes |
| IPv6 base header | 40 bytes |
| `/26` host bits | 6 |
| `/26` total addresses | 64 |
| Conventional `/26` usable hosts | 62 |
| `/26` subnet mask | `255.255.255.192` |
| TCP handshake | SYN → SYN-ACK → ACK |
| DHCP | Discover → Offer → Request → Acknowledge |
| DHCP server / client | UDP `67` / UDP `68` |
| DNS | Port `53` over UDP and TCP |
| TCP minimum header | 20 bytes; variable length |
| UDP header | 8 bytes; fixed length |
| Remote-access example | TCP `22` |
| HTTPS example | TCP `443` for common HTTP/1.1 and HTTP/2 deployments; HTTP/3 uses QUIC over UDP |
| DNS records | A = IPv4; AAAA = IPv6; CNAME = alias |
| Traceroute | IPv4 TTL / IPv6 Hop Limit; ICMP Time Exceeded from responding hops |
| Oversized IPv6 packet | Router sends ICMPv6 Packet Too Big; source must adapt |

## 8.3 Common comparison questions

| Compare | Core distinction |
|---|---|
| OSI vs TCP/IP | Seven-layer reference model vs Internet protocol model, commonly four layers |
| Hub vs switch vs router | Repeat signals vs forward by MAC vs route by IP |
| Layer 2 vs Layer 3 switch | MAC forwarding vs MAC forwarding plus IP routing |
| MAC vs IP | Local-link delivery vs logical routing across networks |
| TCP vs UDP | Reliable ordered stream vs lightweight datagrams without built-in guarantees |
| IPv4 vs IPv6 | 32-bit vs 128-bit addressing, plus differences in headers and local discovery |
| NAT vs PAT | Address translation vs address-and-port translation |
| Authentication vs authorization | Identity vs permissions |
| Symmetric vs asymmetric | Shared secret key vs public/private key pair |
| IDS vs IPS | Detect and alert vs detect and prevent |
| Vulnerability assessment vs penetration test | Identify weaknesses vs test exploitability in an authorized simulation |

## 8.4 The developer's end-to-end packet mental model

When an application calls a remote service, reason through the path in this order:

1. **Name:** DNS resolves the hostname to an IP address, unless a usable result is already cached.
2. **Route:** the host consults its routing table and chooses the most specific matching route and next hop.
3. **Link address:** ARP (IPv4) or Neighbor Discovery (IPv6) obtains the local next-hop link-layer address when needed.
4. **Transport:** the application uses TCP or UDP (or a higher-level transport such as QUIC over UDP), depending on protocol and application requirements.
5. **Forwarding:** switches forward local frames; routers forward IP packets between networks.
6. **Security:** TLS or a VPN can protect traffic, depending on where and how they are configured.
7. **Application protocol:** HTTP or another application protocol carries the request and response.
8. **Return path:** responses travel back through the network; stateful devices such as NAT gateways use their mappings to direct returning traffic appropriately.

---

# 9. Self-test questions

Try answering without looking at the notes. Focus on explaining the *reasoning*, not only recalling a phrase.

1. Name all seven OSI layers and explain the responsibility of each.
2. How does the four-layer TCP/IP model map to OSI?
3. Walk through encapsulation from application data to physical signals.
4. How does a Layer 2 switch decide where to forward a frame?
5. Why does a host need both an IP address and a MAC address?
6. When the destination is remote, which MAC address is used in the first Ethernet frame, and why?
7. What does ARP resolve? Why does a host not ARP for a remote server's MAC address?
8. What problem does STP prevent, and what does it not do?
9. For `192.168.10.70/26`, show how you determine the network, broadcast, and usable range.
10. Split `192.168.0.0/24` into four equal subnets. How many usable host addresses does each have?
11. What does each letter in DHCP DORA represent, and which UDP ports are used?
12. Explain how PAT allows multiple private devices to share one public IPv4 address.
13. Why is UDP not automatically lower-latency than TCP?
14. What does the third TCP handshake message confirm?
15. Explain sequence numbers, cumulative ACKs, retransmission, flow control, and congestion control separately.
16. What is the TCP five-tuple, and why can many clients use the same server port?
17. Walk through an uncached DNS lookup and explain A, AAAA, CNAME, and TTL.
18. What does certificate validation establish in HTTPS, and what does HTTPS not guarantee?
19. Explain the URL-to-render process, including where caches and connection reuse can skip work.
20. What does a `*` in traceroute mean, and what does it not prove?
21. Contrast IPv4 fragmentation with IPv6 router behavior when a packet exceeds the outgoing MTU.
22. A gateway responds, but public IP connectivity fails. Which fault domain would you investigate next?
23. Public IP connectivity works, but domain names do not resolve. What would you investigate?
24. What should happen before rebuilding a potentially compromised host, where feasible?
25. Why must volumetric DDoS mitigation happen upstream of a saturated Internet link?
26. How would you connect three branch offices securely while avoiding single points of failure?

---

# 10. Topics to add later

These appeared as standalone prompts in the supplied notes but did not include an answer. They are intentionally left unanswered rather than filled in with material that was not in the source.

- [ ] **Difference between a session and a socket.** The source covers sockets and the OSI Session layer separately, but does not provide a direct comparison.
- [x] **Connection-oriented vs connectionless communication.** Substantially covered in [3.1 TCP vs UDP](#31-differentiate-tcp-and-udp); add a separate answer only if you need a broader comparison beyond TCP and UDP.

---

## Accuracy reminders

Keep these distinctions clear in interviews:

1. **NAT vs PAT:** many private devices sharing one public IP describes the common PAT/NAPT case specifically. NAT is the broader address-translation concept.
2. **STP scope:** STP prevents Layer 2 loops in bridged Ethernet networks. Use routing for inter-site IP connectivity; use STP within relevant Layer 2 switching domains.
3. **STP failover:** an alternate path may become available after topology recalculation, but do not promise uninterrupted connectivity. Convergence and impact depend on the STP version and design.
4. **Data Link reliability:** Layer 2 commonly provides frame-error detection. Retransmission is not a universal Data Link guarantee; it depends on the link technology or protocol.
5. **Transport reliability:** TCP provides reliable, ordered delivery. UDP does not provide those guarantees by itself. Do not say the Transport layer always ensures ordering or retransmission.
6. **TLS terminology:** SSL is obsolete. For modern secure communication, refer to TLS.
7. **IPv6 fragmentation:** IPv6 routers do not fragment packets. The sending host is responsible for fragmentation when needed, using the IPv6 Fragment extension header.
8. **MAC address behavior:** a MAC address is used for local-link delivery; do not describe it as the end-to-end address across the Internet.
9. **OSI examples:** Session and Presentation are useful conceptual OSI responsibilities, but modern Internet stacks do not necessarily implement them as distinct protocol layers.
10. **Threat categories:** SQL injection and XSS are web-application vulnerabilities; DoS/DDoS and MitM are different categories of threat. They are not all attacks at the same network layer.
11. **Symmetric vs asymmetric:** do not say asymmetric cryptography is simply “more secure.” They solve different problems and are commonly used together.
12. **Wireless security:** hiding an SSID or using MAC filtering should not be presented as strong security controls. Prioritize modern encryption, strong credentials, firmware updates, segmentation, and monitoring.

---

## Suggested revision cadence

- **Day 1:** Read the guide and speak every core answer aloud.
- **Day 2:** Recall the one-line sheet from memory; revisit only weak topics.
- **Day 4:** Complete the self-test without notes.
- **Day 7:** Run a mock interview: answer each question in 30–60 seconds, then expand only when asked.
- **Day 14 and Day 30:** Repeat the self-test and focus on questions you still cannot explain clearly.
- **Before the interview:** Review the quick-recall sheet, protocol numbers, packet journey, troubleshooting sequence, and scenario answers.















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

