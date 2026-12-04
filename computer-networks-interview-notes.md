# Computer Networks — Interview Notes for Software Engineers

> **Purpose:** a compact, structured reference for understanding, explaining, and revising computer-networking concepts in software engineering interviews.
>
> **Coverage:** 35 consolidated answered topics, scenario questions, quick-revision tables, and a small backlog of incomplete source notes.

## How to use this file

1. **Learn:** read the *Interview answer* first. It is the version to practise saying aloud in 30–60 seconds.
2. **Understand:** read the mechanism, sequence, or comparison underneath it. Do not memorise words without understanding the packet flow.
3. **Recall:** hide the answer and explain the topic from the *Quick recall* cue. Then answer the original question aloud.
4. **Revise:** revisit difficult topics after 1, 3, 7, 14, and 30 days. Spend most of the time retrieving answers from memory, not rereading them.
5. **Go deeper:** use the scenario questions to connect multiple concepts, as interviewers often do for experienced developers.

### A reliable answer structure

For most networking questions, answer in this order:

**Definition → How it works → Why it matters / trade-off → Example.**

Keep the opening answer short. Add implementation details only when the interviewer asks, or when they make the explanation clearer.

## Contents

- [1. Networking foundations](#1-networking-foundations)
- [2. Transport and application protocols](#2-transport-and-application-protocols)
- [3. IP addressing and subnetting](#3-ip-addressing-and-subnetting)
- [4. Network security](#4-network-security)
- [5. System-design and scenario questions](#5-system-design-and-scenario-questions)
- [6. Rapid revision sheet](#6-rapid-revision-sheet)
- [7. Incomplete topics to add later](#7-incomplete-topics-to-add-later)
- [8. Accuracy notes and points to remember](#8-accuracy-notes-and-points-to-remember)

---

# 1. Networking foundations

## 1.1 Explain the OSI model and the responsibility of each layer

**Interview answer**

The **Open Systems Interconnection (OSI) model** is a seven-layer reference model that separates the responsibilities involved in network communication. From Layer 7 to Layer 1: Application provides network services to applications; Presentation handles data representation, translation, compression, and encryption; Session manages communication dialogs; Transport provides process-to-process delivery; Network handles logical addressing and routing; Data Link handles framing and delivery over a local link; and Physical transmits bits as signals over the medium. Data is encapsulated as it moves down the sender's stack and decapsulated as it moves up the receiver's stack.

### Layer-by-layer reference

| Layer | Name | Main responsibility | Examples / useful associations |
|---:|---|---|---|
| 7 | Application | Network services used by application software | HTTP, DNS, SMTP, FTP |
| 6 | Presentation | Data format, translation, encoding, compression, encryption-related representation | Character encoding, data formats |
| 5 | Session | Establishes, manages, and terminates communication dialogs | Session/dialog management and synchronization |
| 4 | Transport | Process-to-process delivery; segmentation; ports; may provide reliability, ordering, and flow control | TCP, UDP |
| 3 | Network | Logical addressing and routing between networks | IP; routers |
| 2 | Data Link | Frames, local-link addressing, and error detection | Ethernet, MAC addresses; Layer 2 switches |
| 1 | Physical | Carries bits as electrical, optical, or radio signals | Cables, connectors, radio, signaling |

### Understand it

- Each layer provides services to the layer above it and relies on the layer below it.
- On the sender, data moves down the stack and receives layer-specific control information.
- On the receiver, the corresponding information is processed as data moves up the stack.
- Real-world protocol suites do not always implement all seven layers as separate components. The OSI model is still useful for explaining responsibilities and troubleshooting.

**Quick recall:** `Application → Presentation → Session → Transport → Network → Data Link → Physical` (Layers 7 → 1).

## 1.2 Compare the OSI model with the TCP/IP model

**Interview answer**

The **OSI model** is a seven-layer conceptual reference model, while the **TCP/IP model** describes the Internet protocol suite and is commonly represented with four layers. TCP/IP combines the OSI Application, Presentation, and Session functions into its Application layer, and combines the OSI Data Link and Physical functions into its Link or Network Access layer. The Transport and Network/Internet functions map closely. OSI is useful for learning and troubleshooting; TCP/IP reflects the protocol architecture used by the Internet.

### Layer mapping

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

**Encapsulation** is the process of adding protocol-specific control information as data moves down the sender's network stack. Each layer treats the data from the layer above as its payload and adds a header; some protocols also add a trailer. **De-encapsulation** is the reverse process at the receiver: each layer processes its own control information and passes the remaining payload to the layer above.

### Typical encapsulation path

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

At the destination, the receiver processes these units in reverse order. For example, an HTTP message can be carried in a TCP segment, inside an IP packet, inside an Ethernet frame.

### Why it matters

Encapsulation lets each layer add the information it needs—such as addresses, ports, sequencing, or integrity checks—without requiring the application to manage lower-layer details.

**Quick recall:** sender = wrap data as it moves down; receiver = unwrap data as it moves up.

## 1.4 Differentiate a hub, a switch, and a router

**Interview answer**

A **hub** repeats incoming signals to all its other ports without examining addresses. A **Layer 2 switch** forwards Ethernet frames based on destination MAC addresses, using its MAC address table. A **router** forwards IP packets between networks by consulting its routing table and selecting a next hop or outgoing interface.

| Device | Typical layer | What it forwards | Forwarding basis | Typical scope |
|---|---|---|---|---|
| Hub | Layer 1 | Bits / physical signals | No address lookup; repeats the signal | Connected physical segment |
| Layer 2 switch | Layer 2 | Ethernet frames | Destination MAC address and MAC table | LAN / VLAN |
| Router | Layer 3 | IP packets | Destination IP address and routing table | Between IP networks |

### Important switch behavior

- **Known unicast:** forward to the port associated with the destination MAC address.
- **Unknown unicast:** flood within the relevant VLAN, except the incoming port.
- **Broadcast:** flood within the relevant VLAN, except the incoming port.

A switch can create separate broadcast domains when ports are assigned to different VLANs. A router separates broadcast domains and routes traffic between IP networks.

**Quick recall:** hub repeats; switch uses MAC; router uses IP.

## 1.5 What is the difference between a Layer 2 switch and a Layer 3 switch?

**Interview answer**

A **Layer 2 switch** forwards frames within a LAN or VLAN using MAC addresses. A **Layer 3 switch** can perform Layer 2 switching and Layer 3 routing, using IP information to forward traffic between networks or VLANs. Layer 3 switching is commonly used for efficient inter-VLAN routing inside an enterprise network.

| Layer 2 switch | Layer 3 switch |
|---|---|
| Primarily operates at the Data Link layer | Operates at Data Link and Network layers |
| Uses MAC addresses for frame forwarding | Uses MAC addresses for switching and IP routes for routing |
| Forwards within a LAN / VLAN | Can route between VLANs / IP subnets |

**Quick recall:** Layer 2 = switch within a network; Layer 3 = switch plus routing capability.

## 1.6 What is routing, and what does a router do?

**Interview answer**

**Routing** is the process of forwarding IP packets between different networks. A router examines the destination IP address, consults its routing table, and forwards the packet through the selected outgoing interface or to a next-hop router.

### Key distinction

A router chooses where to send a packet based on its **destination IP address**. The frame used to carry that packet across the current local link uses local link-layer addresses. Those MAC addresses can change at each routed hop, while the source and destination IP addresses generally remain end-to-end unless a mechanism such as NAT modifies them.

**Quick recall:** routing = choose the next hop for an IP packet.

## 1.7 Why does a device need both a MAC address and an IP address?

**Interview answer**

An **IP address** provides logical addressing so packets can be routed across networks. A **MAC address** is used for local-link frame delivery to the next receiver. IP answers where the packet is ultimately intended to go; MAC identifies the interface that should receive the frame on the current link.

### Local destination vs remote destination

- **Destination on the same local network:** the sender puts the destination host's MAC address in the frame.
- **Destination on another network:** the sender puts the default gateway's MAC address in the frame, while the IP packet retains the remote destination IP address.

When a router forwards the packet, it removes the incoming link-layer frame and sends the IP packet in a new frame for the next link. Therefore, Layer 2 MAC addresses are local to each link and generally change at routers.

| IP address | MAC address |
|---|---|
| Network layer | Data-link layer |
| Logical addressing and routing | Local frame delivery |
| Used across IP networks | Used on the current local link |
| Generally remains end-to-end across routed hops | Replaced for each new routed link |

**Quick recall:** IP = destination across networks; MAC = next receiver on this link.

## 1.8 How does a switch learn and use MAC addresses?

**Interview answer**

A switch learns MAC addresses by inspecting the **source MAC address** of each incoming Ethernet frame and recording the address, incoming port, and VLAN in its MAC address table. It then looks up the **destination MAC address** to decide where to forward the frame. Known unicast traffic is sent to the mapped port; unknown unicast and broadcast traffic are flooded within the VLAN. Dynamically learned entries age out after inactivity.

### Learning and forwarding sequence

1. A frame arrives on a switch port.
2. The switch learns the source MAC address and associates it with the incoming port and VLAN.
3. It looks up the destination MAC address.
4. It forwards a known unicast frame to the mapped port, or floods an unknown unicast / broadcast frame within the VLAN as appropriate.
5. It ages out dynamic entries after a period of inactivity.

If a known destination maps to the same port on which the frame arrived, the switch filters the frame rather than sending it back out that port. If the same source MAC is later seen on another port, the table can be updated to reflect its new location.

**Quick recall:** learn from the source MAC; forward using the destination MAC.

## 1.9 How does ARP resolve an IP address into a MAC address?

**Interview answer**

**Address Resolution Protocol (ARP)** resolves an IPv4 next-hop address to a link-layer address on the local network. The host first checks its ARP cache. If there is no valid entry, it broadcasts an ARP Request; the device that owns the requested IPv4 address normally replies with its MAC address. The sender caches the mapping and uses that MAC address in the Ethernet frame.

### ARP flow

1. **Cache lookup:** check for an existing IPv4-to-MAC mapping.
2. **ARP Request:** if needed, broadcast a request for the local next-hop IPv4 address.
3. **ARP Reply:** the device that owns the address returns its MAC address.
4. **Frame transmission:** cache the mapping and send the frame to that MAC address.

### A crucial remote-network detail

If the destination IP is on another network, the host does **not** ARP for the remote host's MAC address. It ARPs for the default gateway's local IPv4 address and sends the frame to the gateway. The IP packet still contains the remote destination IP address.

IPv6 does not use ARP; it uses **Neighbor Discovery**, based on ICMPv6, for address resolution and related local-link functions.

**Quick recall:** ARP resolves the local *next hop*, not an arbitrary remote IP address.

## 1.10 What is the purpose of Spanning Tree Protocol (STP)?

**Interview answer**

The **Spanning Tree Protocol (STP)** prevents Layer 2 loops in bridged Ethernet networks. Switches exchange control information, elect a root bridge, and determine which paths should forward traffic and which redundant paths should be blocked. If the active topology changes, STP can recalculate the topology and make an alternate path available.

### Why it is needed

Redundant switch links improve resilience, but an unmanaged Layer 2 loop can cause frames to circulate and be duplicated. STP creates a loop-free logical topology while retaining redundant links as potential alternatives.

**Quick recall:** STP = prevent Layer 2 loops while retaining path redundancy.

## 1.11 What is a Single Point of Failure (SPOF) in a network?

**Interview answer**

A **Single Point of Failure (SPOF)** is a component, link, service, or dependency whose failure makes a network service or critical network segment unavailable because there is no effective redundant component or alternate path.

### Common examples

- A single edge router or firewall through which all external traffic must pass.
- One core switch with no alternate switching path.
- One Internet or WAN uplink.
- One DNS service on which clients depend.
- A device whose only power source can fail.

### How to reduce SPOFs

Use device redundancy, alternate network paths, and multiple independent service instances or locations. Redundancy must not share the same hidden dependency: two devices connected to one power source or one upstream link may still leave a SPOF. Test failover regularly; redundant equipment is useful only if it can actually take over.

**Quick recall:** identify the dependency whose single failure breaks the service; add and test an independent alternative.

## 1.12 What is ALOHA in computer networks?

**Interview answer**

**ALOHA** is an early random-access protocol for sharing a common communication medium. Developed at the University of Hawaii in the 1970s, it allowed multiple devices to transmit without a central controller scheduling every transmission. If transmissions collide, the protocol needs a way to handle the collision and retry. ALOHA was an important early contribution to the development of shared-medium communication methods.

**Quick recall:** ALOHA = shared medium + random access + collision handling.

---

# 2. Transport and application protocols

## 2.1 Differentiate TCP and UDP

**Interview answer**

**TCP** is connection-oriented and provides a reliable, ordered byte stream using acknowledgements, retransmissions, and flow control. **UDP** is connectionless and sends independent datagrams without guaranteeing delivery, ordering, or retransmission. TCP is useful when correctness and ordered delivery matter; UDP is useful when low overhead and application-controlled timing are important.

| TCP | UDP |
|---|---|
| Connection-oriented | Connectionless |
| Reliable delivery through acknowledgements and retransmissions | No built-in delivery guarantee or retransmission |
| Ordered byte stream | Independent datagrams; no ordering guarantee |
| More protocol overhead | Lower protocol overhead |
| Common for web and many application protocols | Common in real-time media, gaming, and other latency-sensitive uses |

**Quick recall:** TCP prioritizes reliable, ordered delivery; UDP provides lightweight datagrams without those built-in guarantees.

## 2.2 What happens during the TCP three-way handshake?

**Interview answer**

The TCP three-way handshake establishes a TCP connection through **SYN → SYN-ACK → ACK**. The client sends SYN to request a connection; the server responds with SYN-ACK to acknowledge the request and provide its initial sequence number; the client replies with ACK. Once the handshake completes, both sides can begin data transmission.

### Sequence

1. **SYN:** client requests a connection and provides its initial sequence number.
2. **SYN-ACK:** server acknowledges the client's sequence number and provides its own initial sequence number.
3. **ACK:** client acknowledges the server's sequence number.

```text
Client                         Server
  | -------- SYN -------------> |
  | <------ SYN-ACK ------------|
  | -------- ACK -------------> |
  |                             |
  |       Connection ready      |
```

**Quick recall:** SYN asks; SYN-ACK accepts and synchronizes; ACK completes.

## 2.3 What is DNS, and how does it work?

**Interview answer**

The **Domain Name System (DNS)** is a distributed naming system that translates domain names into IP addresses. When an application needs to reach a domain, it obtains the corresponding DNS result—often through a configured DNS resolver—and then uses the returned address to connect to the destination server.

### Simplified flow

1. An application needs the address for a hostname.
2. The device or configured resolver checks available cached information.
3. A DNS query is sent to a resolver when needed.
4. The resolver obtains the relevant DNS answer and returns it.
5. The application can use the IP address to establish a network connection.

**Why developers care:** a service may be healthy by IP address but unreachable by hostname because of DNS configuration, stale records, or resolution problems.

**Quick recall:** DNS = name-to-address resolution.

## 2.4 How does DHCP assign IP addresses?

**Interview answer**

The **Dynamic Host Configuration Protocol (DHCP)** automatically supplies network configuration to clients. A DHCP server offers an available IP address as a lease; the client requests the offered address, and the server acknowledges the assignment. The client can then configure its IP address, subnet mask, default gateway, and other supplied network settings.

### Standard DHCP sequence

The complete common IPv4 exchange is remembered as **DORA**:

1. **Discover:** client looks for DHCP servers.
2. **Offer:** server offers an address and configuration.
3. **Request:** client requests the offered address.
4. **Acknowledge:** server confirms the lease.

**Quick recall:** DHCP automates address configuration; DORA = Discover, Offer, Request, Acknowledge.

---

# 3. IP addressing and subnetting

## 3.1 Compare IPv4 and IPv6

**Interview answer**

IPv4 and IPv6 provide logical addressing and routing for IP packets. **IPv4 uses 32-bit addresses**, while **IPv6 uses 128-bit addresses**, giving IPv6 a vastly larger address space. IPv6 has a fixed 40-byte base header, uses ICMPv6 Neighbor Discovery instead of ARP, has no broadcast, and handles fragmentation differently. Because IPv4 and IPv6 are distinct protocols, dual-stack operation is commonly used during migration.

| Feature | IPv4 | IPv6 |
|---|---|---|
| Address length | 32 bits | 128 bits |
| Notation | Dotted decimal, e.g. `192.168.1.10` | Colon-separated hexadecimal, e.g. `2001:db8::10` |
| Base header | Variable, 20–60 bytes | Fixed 40 bytes; optional features use extension headers |
| Local address resolution | ARP | Neighbor Discovery using ICMPv6 |
| Broadcast | Supported | No broadcast; multicast is used for group delivery |
| Router fragmentation | Routers may fragment packets | Routers do not fragment packets; source hosts handle fragmentation when needed |
| Address configuration | Manual or DHCP are common | SLAAC and DHCPv6 are supported |
| NAT for address conservation | Common | Normally not required for address conservation |

### Additional points

- IPv4 has about 4.3 billion possible addresses.
- IPv6 supports multicast and anycast; it does not use broadcast.
- IPv6's larger address space reduces the need for NAT purely to conserve addresses. Firewalls are still important.

**Quick recall:** IPv4 = 32-bit + ARP + broadcast; IPv6 = 128-bit + Neighbor Discovery + no broadcast.

## 3.2 Differentiate NAT and PAT. How can many devices share one public IP?

**Interview answer**

**Network Address Translation (NAT)** changes IP addresses in packets as they pass between networks. **Port Address Translation (PAT)** is a form of NAT that also translates transport-layer port numbers, allowing many private devices and flows to share one public IPv4 address. The NAT gateway records each mapping so that returning traffic can be delivered to the correct internal device.

### How PAT works

1. An internal device sends a packet with a private source IP address and source port.
2. The NAT gateway replaces the private source IP with its public IP and selects a translated source port.
3. The gateway records the mapping in a translation table.
4. A reply arrives at the public IP and translated port.
5. The gateway finds the mapping, restores the internal destination IP and port, and forwards the packet to the correct device.

### NAT vs PAT

| NAT | PAT |
|---|---|
| General technique for translating IP addresses | NAT variant that also translates port numbers |
| Can map addresses between private and public address spaces | Commonly allows many private devices to share one public IPv4 address |
| Does not inherently mean many-to-one sharing | Distinguishes concurrent flows using transport ports and mapping state |

**Important:** the common home/office setup in which many devices share one public IPv4 address is specifically **PAT** (also called NAPT or NAT overload), not merely address translation in the abstract.

NAT/PAT conserves public IPv4 addresses, but it is **not a replacement for a firewall**. A firewall applies explicit traffic-control policy and may perform additional inspection.

**Quick recall:** NAT changes addresses; PAT changes addresses plus ports, enabling many-to-one sharing.

## 3.3 Explain subnetting using `192.168.0.0/24` split into four subnets

**Interview answer**

**Subnetting** divides a larger IP network into smaller logical networks. For `192.168.0.0/24`, borrowing two host bits creates `2² = 4` subnets. Each resulting `/26` subnet has six host bits, giving `2⁶ − 2 = 62` usable IPv4 host addresses—enough for the requirement of 50 devices per department.

### Result

| Subnet | Network / CIDR | First usable | Last usable | Broadcast |
|---:|---|---|---|---|
| 1 | `192.168.0.0/26` | `192.168.0.1` | `192.168.0.62` | `192.168.0.63` |
| 2 | `192.168.0.64/26` | `192.168.0.65` | `192.168.0.126` | `192.168.0.127` |
| 3 | `192.168.0.128/26` | `192.168.0.129` | `192.168.0.190` | `192.168.0.191` |
| 4 | `192.168.0.192/26` | `192.168.0.193` | `192.168.0.254` | `192.168.0.255` |

### Calculation

- Original network: `/24` leaves 8 host bits.
- Borrow 2 bits: `2² = 4` subnets.
- Remaining host bits: `8 − 2 = 6`.
- Addresses per subnet: `2⁶ = 64`.
- Usable host addresses in a conventional IPv4 subnet: `64 − 2 = 62` (excluding network and broadcast addresses).

**Quick recall:** `/24 → /26` means 4 subnets, 64 addresses per subnet, 62 conventionally usable hosts.

---

# 4. Network security

## 4.1 What is a VPN, and how does it secure communication over an insecure network?

**Interview answer**

A **Virtual Private Network (VPN)** creates a protected communication tunnel over a public or otherwise untrusted network. It uses encryption to protect traffic carried through the tunnel, helping preserve confidentiality and integrity while a user or site communicates with a private network.

### Key idea

The public network still carries the traffic, but the VPN protects the traffic inside the tunnel. The exact traffic covered depends on the VPN configuration.

**Quick recall:** VPN = protected tunnel across an untrusted network.

## 4.2 Differentiate authentication and authorization

**Interview answer**

**Authentication** verifies who a user or device is. **Authorization** determines what that authenticated identity is allowed to access or do. Authentication answers “Who are you?”; authorization answers “What are you allowed to do?”

| Authentication | Authorization |
|---|---|
| Verifies identity | Checks permissions |
| Often uses passwords, certificates, or other credentials | Uses roles, policies, privileges, or access-control rules |
| Happens before access is granted | Determines permitted actions after identity is established |

**Quick recall:** AuthN = identity; AuthZ = permissions.

## 4.3 What is the principle of least privilege?

**Interview answer**

The **Principle of Least Privilege (PoLP)** means giving each user, application, or system only the permissions required to perform its essential tasks—and no more. It reduces the impact of mistakes or compromised accounts by limiting unnecessary access to systems and data.

### Network example

Assign network access according to roles and responsibilities. A service or user should be able to reach only the network resources required for its function.

**Quick recall:** minimum access required, for the minimum necessary scope.

## 4.4 Explain defense in depth

**Interview answer**

**Defense in depth** is a security strategy that uses multiple, complementary layers of controls. If one control fails or is bypassed, other controls still provide protection. In network security, the layers may include firewalls, access controls, segmentation, encryption, intrusion detection and prevention, and regular security reviews.

**Quick recall:** do not rely on one security control; layer independent protections.

## 4.5 What is encryption, and why is it important for network traffic?

**Interview answer**

**Encryption** transforms readable plaintext into ciphertext using a cryptographic algorithm and key. The ciphertext is intended to be understandable only to parties with the appropriate decryption capability. Encrypting network traffic protects sensitive data from being read by unauthorized parties if the traffic is intercepted.

### Core terms

- **Plaintext:** original readable data.
- **Ciphertext:** encrypted data.
- **Encryption key:** keying material used by the encryption process.
- **Decryption:** recovering the original data using the appropriate key.

**Quick recall:** encryption protects confidentiality by making intercepted data unreadable without the key.

## 4.6 Compare symmetric and asymmetric encryption

**Interview answer**

**Symmetric encryption** uses the same secret key to encrypt and decrypt data. **Asymmetric cryptography** uses a related public/private key pair. Symmetric encryption is generally faster and is well suited to bulk data; asymmetric cryptography supports functions such as authentication, digital signatures, and key establishment, but its operations are generally more computationally expensive.

| Symmetric | Asymmetric |
|---|---|
| One shared secret key | Public/private key pair |
| Efficient for encrypting large amounts of data | Useful for identity, signatures, and establishing shared secrets |
| Secure key distribution is an important challenge | Public key can be shared; private key must be protected |

**Quick recall:** symmetric = shared secret and fast bulk encryption; asymmetric = public/private key pair and identity/key-establishment uses.

## 4.7 What are SSL and TLS, and how do they secure Internet communication?

**Interview answer**

**Transport Layer Security (TLS)** is a cryptographic protocol that protects communication between a client and a server. During connection setup, the client and server negotiate security parameters and establish keys; the server can be authenticated using a digital certificate. The resulting protected connection provides confidentiality and integrity for data in transit.

### Remember

- TLS protects data against unauthorized reading and tampering while it is in transit.
- Digital certificates help the client verify the server's identity.
- **SSL is the predecessor of TLS and is obsolete**; modern systems should use TLS rather than SSL.

**Quick recall:** TLS = authenticated (as configured) and encrypted client-server channel with integrity protection.

## 4.8 What are digital certificates and Certificate Authorities (CAs)?

**Interview answer**

A **digital certificate** binds an entity's identity to a public key. A **Certificate Authority (CA)** is a trusted organization that validates certificate requests according to its rules and issues certificates. During TLS, a client can validate the server's certificate and use the associated public-key information as part of establishing trust and a secure connection.

### Common uses

- Website and service authentication for TLS.
- Email protection, such as S/MIME.
- Code signing.

**Quick recall:** certificate = identity-to-public-key binding; CA = trusted issuer.

## 4.9 Differentiate IDS and IPS

**Interview answer**

An **Intrusion Detection System (IDS)** monitors network traffic or system events for suspicious activity and alerts administrators. An **Intrusion Prevention System (IPS)** can detect suspicious activity and also take action—such as blocking or modifying traffic—to prevent or limit it.

| IDS | IPS |
|---|---|
| Detects and alerts | Detects and can actively block or prevent |
| Often deployed for monitoring and visibility | Often placed where it can inspect and affect traffic |

**Quick recall:** IDS = detect and alert; IPS = detect and take preventive action.

## 4.10 What is a DDoS attack, and how can it be mitigated?

**Interview answer**

A **Distributed Denial of Service (DDoS)** attack attempts to make a service unavailable by overwhelming it with traffic or requests from multiple sources. Mitigation can include traffic filtering, rate limiting, anomaly detection, load balancing, caching, dedicated DDoS protection services, and sufficient network and service capacity.

### Mitigation themes

- Identify and filter abnormal traffic.
- Apply rate limits and suitable traffic-management policies.
- Use load balancing and caching where appropriate.
- Use an upstream or dedicated DDoS protection service.
- Plan capacity and incident response for traffic spikes.

**Quick recall:** DDoS = distributed traffic overload; mitigate through detection, filtering, rate control, distribution, and upstream protection.

## 4.11 What are best practices for securing a wireless network?

**Interview answer**

Secure a wireless network by using strong modern Wi-Fi encryption such as WPA2 or WPA3, setting strong unique credentials, keeping access-point firmware updated, separating guest devices from internal systems, and monitoring for suspicious activity. Network segmentation and access controls reduce the impact of an unauthorized or compromised device.

### Practical checklist

- Use WPA2-AES or WPA3, as supported by the environment.
- Use strong, unique Wi-Fi credentials.
- Update access-point firmware regularly.
- Keep guest devices on a separate guest network.
- Monitor network activity and apply appropriate detection and prevention controls.

**Quick recall:** strong encryption + strong credentials + patching + guest isolation + monitoring.

## 4.12 What is Network Access Control (NAC)?

**Interview answer**

**Network Access Control (NAC)** enforces policies that determine which users and devices can connect to network resources. It can authenticate devices or users and check device compliance before allowing access. Common building blocks include 802.1X, NAC policy systems, endpoint security checks, and network segmentation using VLANs.

### Technologies mentioned in the source material

- **802.1X:** port-based network access authentication.
- **NAC systems:** enforce access policies and assess device compliance.
- **Endpoint security:** checks security posture, such as antivirus and firewall requirements.
- **VLANs / segmentation:** isolate traffic according to security requirements.

**Quick recall:** NAC = decide who and what may connect, based on identity and device-policy compliance.

## 4.13 What is the difference between vulnerability assessment and penetration testing?

**Interview answer**

A **vulnerability assessment** identifies and evaluates known weaknesses, vulnerabilities, and misconfigurations in systems or networks. A **penetration test** uses an authorized, controlled simulation of attacks to evaluate whether weaknesses can be exploited and how effective the security controls are. Both help an organization understand and reduce security risk.

| Vulnerability assessment | Penetration testing |
|---|---|
| Finds and prioritizes potential weaknesses | Tests the practical exploitability and impact of weaknesses |
| Often uses automated scanning plus analysis | Uses controlled testing and human analysis |
| Broad view of known vulnerabilities and misconfigurations | Demonstrates how weaknesses may be combined or exploited |

**Quick recall:** assessment = find weaknesses; penetration test = safely test what those weaknesses could allow.

## 4.14 What are common network and application threats, and how can they be mitigated?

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

**Quick recall:** map each threat to a control that directly addresses its failure mode; network threats and web-application threats are related but not identical categories.

---

# 5. System-design and scenario questions

## 5.1 How would you connect multiple branch offices securely and reliably?

**Interview answer**

Give each branch a separate, non-overlapping IP subnet so addressing and routing remain manageable. Connect the sites through a suitable secure WAN or VPN architecture, provide redundant network devices and links for critical paths, and monitor and test failover. Use VLANs and STP within local Layer 2 switching domains to control segmentation and prevent Ethernet loops; use routing to connect distinct IP networks and branch sites.

### Design outline

1. **Addressing:** allocate a distinct subnet to each branch. The source example uses `192.168.1.0/24`, `192.168.2.0/24`, and `192.168.3.0/24` for three branches.
2. **Inter-site connectivity:** use a secure WAN/VPN design appropriate to the organization.
3. **Routing:** route traffic between branch subnets; maintain clear routing and failover behavior.
4. **Local Layer 2 resilience:** use STP where redundant Ethernet switching paths could create Layer 2 loops.
5. **Availability:** add independent routers, links, power, and critical service instances where needed to remove SPOFs.
6. **Security:** apply access controls, segmentation, encryption, and monitoring.
7. **Testing:** validate routing, security policy, and failover instead of assuming redundancy works.

**Quick recall:** separate subnets + secure inter-site connectivity + routing + local STP + independent redundancy + tested failover.

## 5.2 Explain how all seven OSI layers contribute to a global company's network

**Interview answer**

Each OSI layer has a distinct responsibility in delivering data between a company's applications and remote services. The Physical layer carries signals; Data Link frames data for the local link; Network routes packets between networks; Transport provides process-to-process delivery; Session represents dialog management; Presentation handles data representation; and Application provides services such as email and web access. The layers work together through encapsulation at the sender and de-encapsulation at the receiver.

### Bottom-to-top example

| Layer | Role in the company network | Example |
|---|---|---|
| 1. Physical | Transmits signals over the medium | Ethernet cable, fibre, or Wi-Fi radio |
| 2. Data Link | Frames data for local delivery and detects link-level errors | Ethernet frame on the office LAN |
| 3. Network | Routes packets toward the destination network | IP routing between offices or toward a server |
| 4. Transport | Provides process-to-process delivery; TCP can provide ordering and reliability | File transfer or application connection |
| 5. Session | Represents management of communication dialogs | Coordinating an application conversation |
| 6. Presentation | Represents data format, encoding, compression, and encryption-related functions | Compressing or translating data representation |
| 7. Application | Provides network services to application software | Email using SMTP; web access using HTTP(S) |

### How the layers work together

An application creates data. The data is passed down the stack, with each layer adding the information needed for its function. The Physical layer transmits the resulting bits or signals. At the destination, the layers process the incoming information in reverse order and deliver the original application data to the appropriate software.

**Quick recall:** each layer solves a different part of delivery; no single layer provides the whole communication path.

---

# 6. Rapid revision sheet

Use this section for a final pass before an interview. Expand the relevant question above when you need the full explanation.

## 6.1 One-line definitions

| Concept | Recall in one line |
|---|---|
| OSI | Seven-layer reference model for separating network responsibilities |
| TCP/IP | Common four-layer model of the Internet protocol suite |
| Encapsulation | Add layer-specific control information as data moves down the sender stack |
| De-encapsulation | Process and remove layer-specific information as data moves up the receiver stack |
| Hub | Repeats signals to other ports |
| Switch | Forwards frames using MAC addresses |
| Router | Forwards packets between networks using IP routing information |
| ARP | Resolves a local IPv4 next-hop address to a MAC address |
| STP | Prevents Layer 2 switching loops |
| SPOF | A single dependency whose failure interrupts a required service |
| TCP | Connection-oriented, reliable, ordered byte stream |
| UDP | Connectionless datagrams without built-in delivery or ordering guarantees |
| DNS | Resolves names to IP addresses |
| DHCP | Automatically leases IP configuration to clients |
| NAT | Translates IP addresses |
| PAT | Translates addresses and ports so many flows can share a public IP |
| VPN | Protected tunnel across an untrusted network |
| Authentication | Verifies identity |
| Authorization | Determines permissions |
| PoLP | Grants only the minimum required permissions |
| IDS | Detects suspicious activity and alerts |
| IPS | Detects and can block suspicious activity |
| NAC | Enforces which users/devices may connect to network resources |

## 6.2 Numbers and sequences worth memorising

| Item | Value / sequence |
|---|---|
| OSI layers | 7: Application, Presentation, Session, Transport, Network, Data Link, Physical |
| Common TCP/IP model | 4 layers: Application, Transport, Internet, Link |
| TCP handshake | SYN → SYN-ACK → ACK |
| DHCP | DORA: Discover → Offer → Request → Acknowledge |
| IPv4 address | 32 bits |
| IPv6 address | 128 bits |
| IPv4 header | 20–60 bytes |
| IPv6 base header | 40 bytes |
| `/24` split into four equal subnets | `/26` each |
| `/26` subnet | 64 total IPv4 addresses; 62 conventionally usable |

## 6.3 Common comparison questions

| Compare | Core distinction |
|---|---|
| Hub vs switch vs router | Repeat signals vs forward by MAC vs route by IP |
| Layer 2 vs Layer 3 switch | MAC switching vs MAC switching plus IP routing |
| MAC vs IP | Local-link delivery vs logical routing across networks |
| TCP vs UDP | Reliable ordered stream vs lightweight datagrams without built-in guarantees |
| OSI vs TCP/IP | Seven-layer reference model vs Internet protocol model, commonly four layers |
| NAT vs PAT | Address translation vs address-and-port translation |
| IPv4 vs IPv6 | 32-bit vs 128-bit addressing, plus differences in headers and local discovery |
| Authentication vs authorization | Identity vs permissions |
| Symmetric vs asymmetric | Shared secret key vs public/private key pair |
| IDS vs IPS | Detect and alert vs detect and prevent |
| Vulnerability assessment vs penetration test | Identify weaknesses vs test exploitability in an authorized simulation |

## 6.4 Packet journey — the developer's mental model

When an application calls a remote service, think through the path in this order:

1. **Name:** DNS resolves the hostname to an IP address.
2. **Transport:** the client uses TCP or UDP, depending on the protocol and application requirements.
3. **Local next hop:** the host determines whether the IP destination is local or remote.
4. **Link address:** ARP (IPv4) or Neighbor Discovery (IPv6) obtains the local next-hop link-layer address when needed.
5. **Forwarding:** switches forward local frames; routers forward IP packets between networks.
6. **Security:** TLS or a VPN can protect traffic, depending on where and how they are configured.
7. **Return path:** responses travel back through the network; stateful devices such as NAT gateways use their mappings to direct returning traffic appropriately.

---

# 7. Incomplete topics to add later

These appeared as standalone notes in the source but did not include answers. They are intentionally left as prompts rather than filled in without source material.

- [ ] **Difference between a session and a socket**
- [x] **Connection-oriented vs connectionless communication** — substantially covered in [2.1 TCP vs UDP](#21-differentiate-tcp-and-udp); add a separate answer only if you want a broader comparison beyond TCP and UDP.

---

# 8. Accuracy notes and points to remember

These clarifications are important because a few statements in the original notes were too broad or could lead to an incorrect interview answer.

1. **NAT vs PAT:** saying “NAT lets many private devices share one public IP” describes the common PAT/NAPT case specifically. NAT is the broader address-translation concept.
2. **Wireless security:** hiding an SSID or using MAC filtering should not be presented as strong security controls. Prioritise WPA2-AES/WPA3, strong credentials, firmware updates, segmentation, and monitoring.
3. **STP scope:** STP prevents Layer 2 loops in bridged Ethernet networks. It is not the mechanism for routing between geographically separate branch offices over a routed WAN. Use routing for inter-site IP connectivity; use STP within relevant Layer 2 switching domains.
4. **STP failover:** an alternate path may become available after topology recalculation, but do not promise literally uninterrupted connectivity. Convergence and impact depend on the STP version and network design.
5. **Data Link reliability:** Layer 2 commonly provides frame-error detection. Retransmission is not a universal Data Link guarantee; it depends on the link technology or protocol.
6. **Transport reliability:** TCP provides reliable, ordered delivery. UDP does not provide those guarantees by itself. Avoid saying that the Transport layer always ensures ordering or retransmission.
7. **TLS terminology:** SSL is obsolete. For modern secure communication, refer to TLS.
8. **IPv6 fragmentation:** IPv6 routers do not fragment packets. The sending host is responsible for fragmentation when needed, using the IPv6 Fragment extension header.
9. **MAC address behaviour:** a MAC address is used for local-link delivery; do not describe it as the end-to-end address across the Internet.
10. **OSI examples:** Session and Presentation are useful conceptual OSI responsibilities, but modern Internet stacks do not necessarily implement them as distinct protocol layers.
11. **Threat categories:** SQL injection and XSS are web-application vulnerabilities, while DoS/DDoS and MitM describe other kinds of threats. They can all affect networked services, but they are not all attacks at the same network layer.
12. **Symmetric vs asymmetric:** avoid saying asymmetric encryption is simply “more secure.” They solve different problems and are commonly used together in secure protocols.

---

*End of notes.*
