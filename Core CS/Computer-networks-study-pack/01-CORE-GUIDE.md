# Computer Networks — Core Guide for Software Engineers

> **Purpose:** understand the path from an application process to a remote service, explain the important networking concepts in interviews, and debug failures systematically.

Priority labels: **P1** must explain · **P2** should understand · **P3** awareness.

---

# 1. The mental model

## 1.1 What is a computer network? — P1

**Interview answer:** A computer network is a group of connected devices that exchange data and share resources using agreed communication protocols. The Internet is a network of interconnected networks.

**Remember:** devices + links + protocols + data exchange.

## 1.2 Client-server vs peer-to-peer — P2

| Model | Meaning | Example |
|---|---|---|
| Client-server | A client requests a service; a server processes the request and responds | Browser calling a web server |
| Peer-to-peer (P2P) | Devices can both request and provide resources directly | Some file-sharing applications |

## 1.3 Network scope and topology — P3

- **PAN:** personal nearby devices.
- **LAN:** home, office, room, or campus.
- **MAN:** metropolitan/city area.
- **WAN:** large geographical area connecting distant networks.
- **Topology:** physical or logical arrangement of devices and links. Common forms: bus, star, ring, mesh, hybrid.

## 1.4 Bandwidth vs latency vs throughput — P1

| Term | Meaning | Developer interpretation |
|---|---|---|
| Bandwidth | Maximum capacity of a connection, usually bits per second | How much data the link can carry |
| Latency | Time taken for data to travel between endpoints | How long a request or packet takes |
| Throughput | Actual amount of data successfully transferred per unit time | What the application really achieves |

**Interview answer:** Bandwidth is capacity, latency is delay, and throughput is achieved transfer rate. Throughput is often lower than bandwidth due to congestion and protocol overhead. A high-bandwidth path can still have high latency.

**Do not confuse:** a large bandwidth number does not guarantee a fast response to a small API request; latency may dominate.

---

# 2. Models and data movement

## 2.1 OSI model — P1

The **Open Systems Interconnection (OSI)** model is a seven-layer reference model. Each layer describes a different responsibility in communication and helps organise troubleshooting.

| Layer | Name | Responsibility | Examples / associations |
|---:|---|---|---|
| 7 | Application | Network services used by application software | HTTP, DNS, SMTP, FTP |
| 6 | Presentation | Representation, translation, encoding, compression, encryption-related representation | Character encoding and data formats |
| 5 | Session | Establishes, manages, and terminates communication dialogs | Dialog management and synchronisation |
| 4 | Transport | Process-to-process delivery, segmentation, ports; may provide reliability, ordering, and flow control | TCP, UDP |
| 3 | Network | Logical addressing and routing between networks | IP, routers |
| 2 | Data Link | Framing, local-link addressing, error detection | Ethernet, MAC addresses, switches |
| 1 | Physical | Carries bits as electrical, optical, or radio signals | Cables, connectors, radio, signalling |

**Memory aid, bottom to top:** Please Do Not Throw Sausage Pizza Away.

**Important nuance:** OSI is a conceptual reference model. Real Internet stacks do not necessarily implement Session and Presentation as separate protocol components.

## 2.2 TCP/IP model and OSI mapping — P1

The TCP/IP model describes the Internet protocol suite and is commonly represented using four layers.

| TCP/IP layer | Approximate OSI mapping | Examples |
|---|---|---|
| Application | Application + Presentation + Session | HTTP, DNS, SMTP |
| Transport | Transport | TCP, UDP |
| Internet | Network | IP |
| Link / Network Access | Data Link + Physical | Ethernet, Wi-Fi link functions |

Some teaching materials use a five-layer model by separating Physical and Data Link.

**Interview distinction:** OSI is a seven-layer reference model; TCP/IP is a practical model of the Internet protocol architecture.

## 2.3 Encapsulation and de-encapsulation — P1

**Interview answer:** Encapsulation adds protocol-specific control information as data moves down the sender's stack. Each layer treats the data from the layer above as its payload and adds a header; some protocols also add a trailer. The receiver removes those layers in reverse order through de-encapsulation.

```text
Application data
      ↓ transport header
TCP segment / UDP datagram
      ↓ IP header
IP packet
      ↓ link-layer header and trailer
Ethernet frame
      ↓ physical transmission
Bits / signals
```

An HTTP message can be carried in a TCP segment, inside an IP packet, inside an Ethernet frame.

## 2.4 Protocol Data Units (PDUs) — P1

A PDU is the unit of data handled at a particular layer.

| Layer | Common PDU name |
|---|---|
| Application | Data |
| Transport | TCP segment / UDP datagram |
| Network | Packet |
| Data Link | Frame |
| Physical | Bits |

**Recall:** data → segment/datagram → packet → frame → bits.

---

# 3. Local network: Ethernet, MAC addresses, and switching

## 3.1 Hub vs switch vs router — P1

| Device | Typical layer | Forwards | Decision basis |
|---|---|---|---|
| Hub | Layer 1 | Physical signals/bits | Repeats incoming signal to other ports |
| Layer 2 switch | Layer 2 | Ethernet frames | Destination MAC address and MAC table |
| Router | Layer 3 | IP packets | Destination IP and routing table |

**Interview answer:** A hub repeats signals, a Layer 2 switch forwards frames using MAC addresses, and a router forwards IP packets between networks using routes.

## 3.2 Other network components — P2

| Component | Role |
|---|---|
| Bridge | Connects network segments and filters frames using MAC addresses; Data Link layer |
| Gateway | Connects networks/systems that may use different protocols or architectures; function can span layers |
| Repeater | Regenerates a signal to extend its reach; Physical layer, does not interpret data |
| NIC | Network interface connecting a device to Ethernet or wireless networking; interface has a MAC address |
| Layer 3 switch | Performs Layer 2 switching and can route between IP subnets/VLANs |

## 3.3 How a switch learns and forwards — P1

**Interview answer:** A switch learns from the **source MAC address** of each incoming frame, recording the MAC address, incoming port, and VLAN in its MAC address table. It looks up the **destination MAC address** to decide where to forward the frame.

- **Known unicast:** forward to the mapped port.
- **Unknown unicast:** flood within the relevant VLAN, except the incoming port.
- **Broadcast:** flood within the relevant VLAN, except the incoming port.
- **Same incoming and destination port:** filter rather than send it back out the same port.
- Dynamic entries age out after inactivity; seeing a source MAC on another port can update the table.

**Recall:** learn from source; forward using destination.

## 3.4 Ethernet frame and FCS — P2

An Ethernet frame includes destination and source MAC addresses, a type/length field, payload, and a **Frame Check Sequence (FCS)**. The FCS contains a CRC-based value used to detect corruption. Error detection does not mean every Data Link technology guarantees retransmission.

## 3.5 Why both IP and MAC addresses? — P1

| IP address | MAC address |
|---|---|
| Logical addressing at the Network layer | Local-link addressing at the Data Link layer |
| Supports routing across IP networks | Delivers a frame on the current link |
| Packet's final destination generally remains the remote host | Frame destination is the next receiver on the current link |

When the destination is remote, the first Ethernet frame is addressed to the **default gateway's MAC address** while the IP packet retains the remote server's destination IP. A router forwards the packet in a new link-layer frame on the next link. NAT can modify IP addressing when configured.

## 3.6 ARP and IPv6 Neighbor Discovery — P1

**ARP** resolves an IPv4 next-hop address to a link-layer address on the local network.

1. The host checks its ARP cache.
2. If no valid entry exists, it broadcasts an ARP Request.
3. The device that owns the requested local IPv4 address normally replies with its MAC address.
4. The sender caches the mapping and sends the frame.

**Remote destination:** the host does not ARP for the remote server's MAC. It ARPs for the local default gateway's IPv4 address and sends the frame to the gateway.

IPv6 does not use ARP; it uses **Neighbor Discovery**, based on ICMPv6. RARP was historically used to discover an IP address from a known MAC address, for example during boot of diskless workstations.

## 3.7 VLANs, access ports, trunks, and STP — P2

- **VLAN:** logically divides a switched network into separate Layer 2 broadcast domains.
- **802.1Q:** common Ethernet VLAN-tagging standard.
- **Access port:** belongs to one VLAN; commonly connects an end device and carries untagged device traffic.
- **Trunk port:** carries multiple VLANs over one link, typically distinguished using 802.1Q tags.
- **STP (Spanning Tree Protocol):** prevents Layer 2 loops in bridged Ethernet networks. Switches elect a root bridge and choose forwarding/blocking paths. Topology changes can make an alternate path available, but failover is not necessarily interruption-free.

**Scope distinction:** STP handles loops in Layer 2 switching domains. Routing connects distinct IP networks or branch offices.

## 3.8 ALOHA — P3

ALOHA is an early random-access protocol for sharing a common medium. Devices can transmit without a central controller scheduling every transmission; collisions require handling and retry.

---

# 4. IP addressing, subnetting, and routing

## 4.1 IP addresses and IPv4 vs IPv6 — P1

An IP address is a logical address used to identify an interface on an IP network so packets can be addressed and routed to it.

| Feature | IPv4 | IPv6 |
|---|---|---|
| Address length | 32 bits | 128 bits |
| Notation | Dotted decimal, e.g. `192.168.1.10` | Colon-separated hexadecimal, e.g. `2001:db8::10` |
| Header | Variable, 20–60 bytes | Fixed 40-byte base header; optional features use extension headers |
| Local address resolution | ARP | Neighbor Discovery using ICMPv6 |
| Broadcast | Supported | No broadcast; multicast used for group delivery |
| Router fragmentation | May fragment packets when permitted | Routers do not fragment transit packets; source handles fragmentation when needed |
| Configuration | Manual or DHCP are common | SLAAC and DHCPv6 are supported |
| NAT for address conservation | Common | Normally not required for address conservation |

Dual-stack operation can be used during migration.

## 4.2 Public and private IPv4 addresses — P1

- **Public IP:** globally unique and routable on the public Internet.
- **Private IP:** used inside private networks; not directly routable on the public Internet.

Private IPv4 ranges:

| CIDR | Range |
|---|---|
| `10.0.0.0/8` | `10.0.0.0` – `10.255.255.255` |
| `172.16.0.0/12` | `172.16.0.0` – `172.31.255.255` |
| `192.168.0.0/16` | `192.168.0.0` – `192.168.255.255` |

## 4.3 Subnet masks, subnetting, and CIDR — P1

- A **subnet mask** marks which IPv4 bits represent the network and which represent the host. `255.255.255.0` is `/24`.
- **Subnetting** divides a larger network into smaller subnetworks for organisation, address allocation, and broadcast-domain separation.
- **CIDR** represents a network using a prefix length, e.g. `192.168.1.0/24` means the first 24 bits identify the network.

### Subnet calculation method

1. Host bits = `32 − prefix length`.
2. Total addresses = `2^(host bits)`.
3. For a conventional IPv4 subnet, usable hosts are generally total addresses minus network and broadcast addresses.
4. Block size in the changing octet = `256 − subnet-mask value in that octet`.

### `/24` example

- Host bits: `32 − 24 = 8`.
- Total addresses: `2^8 = 256`.
- Conventional usable host addresses: `256 − 2 = 254`.

### Split `192.168.0.0/24` into four `/26` subnets

Borrow 2 bits: `2^2 = 4` subnets. Each `/26` leaves 6 host bits: 64 total addresses and 62 conventionally usable hosts.

| Network | First usable | Last usable | Broadcast |
|---|---|---|---|
| `192.168.0.0/26` | `192.168.0.1` | `192.168.0.62` | `192.168.0.63` |
| `192.168.0.64/26` | `192.168.0.65` | `192.168.0.126` | `192.168.0.127` |
| `192.168.0.128/26` | `192.168.0.129` | `192.168.0.190` | `192.168.0.191` |
| `192.168.0.192/26` | `192.168.0.193` | `192.168.0.254` | `192.168.0.255` |

### Find the subnet for `192.168.10.70/26`

- Mask: `255.255.255.192`.
- Block size: `256 − 192 = 64`.
- Blocks: `0–63`, `64–127`, `128–191`, `192–255`.
- `.70` falls in `64–127`.
- Network: `192.168.10.64`.
- Broadcast: `192.168.10.127`.
- Usable range: `192.168.10.65`–`192.168.10.126` (62 hosts).

## 4.4 Default gateway, broadcast, and loopback — P2

- **Default gateway:** router address used as the next hop for destinations outside the local subnet.
- **Broadcast address:** in a conventional IPv4 subnet, address with all host bits set to `1`; sends to all hosts in that subnet.
- **Loopback:** `127.0.0.1` sends traffic back to the same machine; useful for testing local networking software.

## 4.5 IPv4 classes — P3

Traditional classful ranges (largely superseded by CIDR):

| Class | First-octet range | General purpose |
|---|---:|---|
| A | 1–126 | Large networks |
| B | 128–191 | Medium-sized networks |
| C | 192–223 | Smaller networks |
| D | Multicast | Multicast |
| E | Experimental | Experimental use |

## 4.6 Routing and next-hop selection — P1

**Interview answer:** Routing forwards IP packets between networks. A host or router consults its routing table and selects the most specific matching route (longest-prefix match). If the route is on-link, the host sends directly to the destination. If the route specifies a router, the host sends the local frame to that next-hop router while the IP packet retains the final destination IP.

| | On-link destination | Routed destination |
|---|---|---|
| Route | Directly connected/on-link | Route with a next-hop router |
| Local frame destination | Destination host's MAC | Next-hop router's MAC |
| IP packet destination | Final destination | Final destination |

**Remember:** routing table chooses the next hop; frame targets the next hop; IP packet targets the final host.

A routing table can contain destination networks, next hops, outgoing interfaces, and metrics. Route preference or metrics can resolve ties between equally specific routes.

## 4.7 Static/dynamic routing and common protocols — P2/P3

| Type | Meaning |
|---|---|
| Static routing | Routes configured manually; predictable, but need manual updates when the network changes |
| Dynamic routing | Routers learn/update routes using routing protocols; adapts to topology changes but needs protocol configuration |
| Distance vector | Routers share route information with neighbours; example: RIP |
| Link state | Routers share link/topology information and calculate paths; example: OSPF |

| Protocol | Type / role | Key point |
|---|---|---|
| RIP | Distance vector | Uses hop count; 15 is maximum usable, 16 means unreachable |
| OSPF | Link state | Calculates shortest paths using Dijkstra's algorithm; uses a cost metric commonly associated with interface bandwidth |
| EIGRP | Described in the source as Cisco-developed hybrid | Uses metrics including bandwidth and delay |
| BGP | Path vector; inter-AS | Exchanges routes between autonomous systems; policy and path attributes influence selection |

An **Autonomous System (AS)** is a set of IP networks under common administrative control and routing policy, identified by an **ASN**. IGPs such as RIP and OSPF exchange routes within an AS. BGP is the widely used inter-AS routing protocol on the Internet.

---

# 5. Network configuration and name resolution

## 5.1 DHCP and DORA — P1

**DHCP** automatically supplies network configuration to clients. The common IPv4 exchange is:

| Step | Message | Purpose |
|---|---|---|
| 1 | Discover (`DHCPDISCOVER`) | Client looks for DHCP servers; commonly broadcast |
| 2 | Offer (`DHCPOFFER`) | Server proposes an address and options/lease duration |
| 3 | Request (`DHCPREQUEST`) | Client selects an offer; initial request is commonly broadcast |
| 4 | Acknowledge (`DHCPACK`) | Server confirms the lease and configuration |

Configuration may include IP address, subnet mask, default gateway, DNS servers, and other options. DHCP server uses UDP 67; client uses UDP 68. The address is leased, not necessarily permanent. Clients normally attempt renewal before expiry.

**Recall:** DORA = Discover → Offer → Request → Acknowledge.

## 5.2 DNS and name resolution — P1

**Interview answer:** DNS is a distributed naming system that returns records for domain names. A client asks a recursive resolver. The resolver checks its cache; on a cache miss it follows delegation through root, TLD, and authoritative name servers, then returns and caches eligible data according to TTL.

```text
Application / OS
      ↓
Recursive resolver ── cache hit? ──> return cached answer
      ↓ cache miss
Root DNS server
      ↓
TLD DNS server (e.g. .com)
      ↓
Authoritative name server
      ↓
Answer → resolver cache → client
```

| Component | Responsibility |
|---|---|
| Recursive resolver | Performs the lookup on the client's behalf; may be organisational, ISP, router, or public service |
| Root server | Refers resolver to the relevant TLD servers |
| TLD server | Refers resolver to authoritative name servers |
| Authoritative server | Supplies the domain's DNS data |

| Record / term | Meaning |
|---|---|
| A | IPv4 address |
| AAAA | IPv6 address |
| CNAME | Alias to another name |
| TTL | How long cacheable DNS data may be retained |

Traditional DNS commonly uses UDP port 53; TCP 53 is also used when needed, including zone transfers and responses that cannot be handled over UDP. A full external lookup may be skipped if the application, OS, or resolver already has a usable cached answer.

**Debugging clue:** a service may work by IP but fail by hostname; investigate DNS configuration, stale records, or resolution failure.

## 5.3 NAT vs PAT — P1

**NAT** changes IP addresses in packets as they pass between networks. **PAT** is a form of NAT that also translates transport-layer port numbers, allowing multiple private devices/flows to share one public IPv4 address.

PAT flow:

1. Internal device sends from a private IP and source port.
2. Gateway replaces the source IP with its public IP and chooses a translated source port.
3. Gateway records the mapping.
4. Reply arrives at the public IP and translated port.
5. Gateway uses the mapping to forward the reply to the correct internal IP and port.

**Distinction:** NAT is the broader address-translation concept; many devices sharing one public IPv4 address is specifically the common PAT/NAPT case. NAT/PAT is not a firewall replacement.

## 5.4 Static vs dynamic IP configuration — P2

- **Static:** administrator manually configures IP address, subnet mask, gateway, and DNS.
- **Dynamic:** DHCP supplies settings automatically, reducing manual configuration work and errors.

---

# 6. Transport: TCP, UDP, ports, and sockets

## 6.1 TCP vs UDP — P1

| Property | TCP | UDP |
|---|---|---|
| Connection model | Connection-oriented | Connectionless |
| Data model | Ordered byte stream; application message boundaries are not preserved | Independent datagrams; message boundaries are preserved |
| Delivery/order | Reliable, in-order byte delivery mechanisms | No built-in delivery or ordering guarantee |
| Loss recovery | Retransmission | No built-in retransmission |
| Flow control | Yes | Not built in |
| Congestion control | Yes | Not built in |
| Header | Variable; minimum 20 bytes | Fixed 8 bytes |

**Interview answer:** TCP provides a reliable, ordered byte stream using acknowledgements, retransmissions, flow control, and congestion control. UDP sends independent datagrams without built-in delivery or ordering guarantees. TCP is common for many web applications and file transfers; UDP is used for some DNS exchanges, voice/video, and online gaming.

Both use checksums for error detection. UDP checksum behaviour differs by IP version: optional in IPv4 and required in IPv6. UDP does not automatically mean lower latency.

## 6.2 TCP three-way handshake — P1

The handshake establishes connection state, exchanges and acknowledges each endpoint's initial sequence number, and confirms communication in both directions.

```text
Client                         Server
  | -------- SYN -------------> |
  | <----- SYN + ACK ----------- |
  | -------- ACK -------------> |
  |                              |
       Connection established
```

- **SYN:** client sends its initial sequence number.
- **SYN-ACK:** server acknowledges the client's SYN and sends its own SYN/initial sequence number.
- **ACK:** client acknowledges the server's SYN, confirming it received the server's sequence information.

Each endpoint chooses its own initial sequence number; they are not the same.

## 6.3 TCP graceful close — P2

A typical graceful close is four steps because each direction is closed independently:

`FIN → ACK → FIN → ACK`

## 6.4 How TCP provides reliability — P1

1. **Sequence numbers:** identify byte positions; help detect gaps and duplicates.
2. **Acknowledgements:** receiver acknowledges the next byte expected; cumulative ACK confirms preceding bytes.
3. **Retransmission:** sender retransmits when loss is inferred from timeout or duplicate-ACK patterns.
4. **Buffering and ordering:** out-of-order data may be buffered until earlier missing data arrives; application receives an ordered byte stream.
5. **Checksum:** invalid segments are discarded; missing acknowledgement can lead to retransmission.
6. **SACK:** when supported by both endpoints, reports received noncontiguous byte ranges in addition to cumulative acknowledgement.

### Reliability vs flow control vs congestion control

- **Reliability:** sequence numbers, ACKs, checksums, buffering, and retransmission support correct ordered delivery.
- **Flow control:** receiver-advertised window prevents sender from overrunning receiver buffers.
- **Congestion control:** adjusts sending behaviour in response to perceived network congestion.

**Recall:** flow control protects the receiver; congestion control responds to the network.

## 6.5 Ports and sockets — P1

An IP address gets a packet to the correct host/interface; it does not identify the receiving application. The transport protocol and destination port help the OS deliver TCP/UDP data to the correct application endpoint.

- **IP address:** identifies destination host/interface for routing.
- **Port:** identifies a transport-layer service endpoint. TCP 443 and UDP 443 are different because the transport protocol differs.
- **Socket:** OS communication endpoint used by an application.
- **Demultiplexing:** OS examines transport protocol and destination port to deliver data to the matching socket.

A TCP connection is normally identified by a five-tuple:

`(protocol, source IP, source port, destination IP, destination port)`

A server has a listening socket; each accepted connection has its own connected socket and communication state. A port is 16 bits: 0–65535. Well-known ports are 0–1023.

---

# 7. Application protocols and web requests

## 7.1 HTTP and HTTPS — P1

**HTTP** is an application-layer request-response protocol used to transfer web pages and resources. It conventionally uses port 80.

**HTTPS** is HTTP carried over TLS. TLS helps provide confidentiality through encryption, integrity protection, and server authentication using certificates. HTTPS conventionally uses port 443 for common HTTP/1.1 and HTTP/2 deployments.

| HTTP | HTTPS |
|---|---|
| Not protected by TLS | Protected by TLS |
| Conventionally port 80 | Conventionally port 443 |
| No TLS-based confidentiality/server authentication | TLS provides encryption, integrity protection, and certificate-based server authentication |

## 7.2 TLS, certificates, and PKI — P1

**Interview answer:** TLS authenticates the server, establishes shared session keys, encrypts application data, and detects tampering in transit. During the handshake the client validates the server's certificate, the peers negotiate parameters and derive shared symmetric keys, and those keys protect application traffic.

Simplified sequence:

1. Establish transport: HTTP/1.1 and HTTP/2 commonly use TCP; HTTP/3 uses QUIC over UDP and incorporates TLS handshake functionality.
2. Server presents a certificate containing identity information and a public key.
3. Client validates the certificate chain, hostname, and validity period.
4. Server proves possession of the corresponding private key as part of the handshake.
5. Peers negotiate parameters and derive shared session keys; final keys are not simply sent directly across the network.
6. Symmetric cryptography protects application data and integrity.

- **Digital certificate:** binds an entity's identity to a public key.
- **Certificate Authority (CA):** validates certificate requests under its rules and issues certificates.
- **PKI:** framework for managing public-key cryptography and certificates; source notes identify CAs, registration authorities, and certificates as building blocks.
- **SSL:** predecessor of TLS and obsolete; use TLS for modern secure communication.
- **Forward secrecy:** ephemeral key exchange can mean compromise of a long-term private key does not normally reveal past sessions.

**Do not overclaim HTTPS:** it protects data in transit between the browser and authenticated server endpoint. It does not prove that the site operator is honest, that the website has no vulnerabilities, or that data remains protected after the server receives it.

## 7.3 HTTP methods and status codes — P1

| Method | Typical purpose |
|---|---|
| GET | Retrieve a resource |
| POST | Submit data; commonly create a resource or trigger processing |
| PUT | Replace or update a resource |
| PATCH | Partially update a resource |
| DELETE | Remove a resource |

| Code | Meaning |
|---:|---|
| 200 | OK — request succeeded |
| 201 | Created — resource created |
| 301 | Moved Permanently — permanent redirect |
| 400 | Bad Request — invalid client request |
| 401 | Unauthorized — authentication required or failed |
| 404 | Not Found — resource not found |
| 500 | Internal Server Error — unexpected server condition |

## 7.4 Other common protocols — P2/P3

| Protocol | Purpose | Port/detail in supplied notes |
|---|---|---|
| FTP | File transfer | Traditional FTP: 21 control, 20 data |
| SMTP | Sends/transfers email | 25 listed as common |
| POP3 | Download-oriented email access | — |
| IMAP | Server-based mailbox synchronisation | — |
| SNMP | Monitor/manage network devices | — |
| Telnet | Remote command-line access; plain text | 23; not appropriate for secure administration |
| SSH | Encrypted remote access | 22 |
| DNS | Name-to-record resolution | 53 UDP/TCP |
| DHCP | Dynamic network configuration | 67 server / 68 client UDP |

## 7.5 CDN — P2

A **Content Delivery Network (CDN)** stores or caches content such as images, video, and scripts on geographically distributed servers. Users can receive content from a nearby edge server, reducing latency and load on the origin. A hostname may resolve to a CDN or intermediary rather than directly to the origin server.

## 7.6 What happens after entering a URL? — P1

**Interview answer:** The browser parses the URL, checks caches and reusable connections, resolves the hostname if needed, routes traffic toward the selected server, establishes transport and TLS when required, sends an HTTP request, receives a response, fetches referenced resources, and renders the page. Caching, connection reuse, HTTP/2, and HTTP/3 may skip, reuse, or overlap steps.

```text
URL entered
   ↓
Parse URL; check browser/local caches
   ↓
DNS lookup if needed
   ↓
Routing + local link-layer delivery
   ↓
TCP or QUIC transport
   ↓
TLS for HTTPS (unless a secure connection is reused)
   ↓
HTTP request
   ↓
Response and referenced resources
   ↓
Parse HTML, apply CSS, run JS, layout and paint
```

Step details:

1. Parse scheme, hostname, optional port, path, query, and fragment. Fragment is normally handled locally and not sent in the HTTP request.
2. Browser/OS may have cached HTTP responses, DNS results, service-worker responses, or reusable connections.
3. DNS provides one or more IP addresses; selected address may belong to origin, CDN, or intermediary.
4. Host consults routing table and chooses next hop; local link-layer address is resolved when needed.
5. HTTP/1.1 and HTTP/2 commonly use TCP; HTTP/3 uses QUIC over UDP. HTTPS uses TLS.
6. Request includes method, path, headers, applicable cookies, and optional body.
7. CDN, reverse proxy, load balancer, application server, cache, or database may participate.
8. Browser parses HTML, fetches stylesheets/scripts/images/fonts as needed, applies CSS, runs JavaScript, lays out, paints, and displays. Fetching and rendering can overlap.

---

# 8. Wireless networking

## 8.1 Wi-Fi and common bands — P2

IEEE 802.11 is the family of standards for wireless LAN communication, commonly known as Wi-Fi. The supplied notes mention versions 802.11a/b/g/n/ac/ax.

| Band | Typical characteristics |
|---|---|
| 2.4 GHz | Longer range and better obstacle penetration; generally more interference and less available capacity |
| 5 GHz | Generally higher speeds and more channels; shorter range and weaker obstacle penetration than 2.4 GHz |

- **SSID:** name identifying a Wi-Fi network.
- **WPA:** wireless security family. WPA2 and WPA3 are newer/stronger than outdated WEP; WPA3 is the newer generation.

## 8.2 Wireless security — P2

Use WPA2-AES or WPA3, strong unique credentials, updated access-point firmware, guest-network isolation, segmentation, and monitoring. Hiding an SSID or using MAC filtering should not be treated as strong security controls.

---

# 9. Troubleshooting and performance

## 9.1 `ping` — P1

`ping` sends ICMP Echo Requests and waits for Echo Replies. It tests reachability and can show round-trip time and packet loss. A failed ping is not conclusive because ICMP may be blocked.

## 9.2 `traceroute` — P1

Traceroute sends probes with progressively increasing IPv4 TTL or IPv6 Hop Limit. Each router decrements the value. When it expires, the router normally drops the probe and returns ICMP Time Exceeded. The source address of the reply identifies a responding hop; the tool measures round-trip time.

- TTL/Hop Limit 1 normally reveals the first responding router; 2 the next, and so on.
- Destination response depends on probe type: traditional UDP probes commonly receive ICMP Port Unreachable, ICMP Echo probes can receive Echo Reply, and TCP probes may receive a TCP response.
- `*` means no expected reply arrived in time; it does not prove the router or path is down.
- Routers may suppress/rate-limit ICMP; firewalls may filter probes; return path may differ from forward path.

## 9.3 MTU and fragmentation — P2

**MTU (Maximum Transmission Unit)** is the largest IP packet a link can carry without fragmentation.

| | IPv4 | IPv6 |
|---|---|---|
| Oversized transit packet | Source or router may fragment if permitted | Router does not fragment transit packet |
| If next-hop link cannot carry packet as-is | With DF set, router drops and typically sends ICMP fragmentation-needed | Router drops and sends ICMPv6 Packet Too Big |
| Who fragments? | Source or router, when permitted | Source only |
| Reassembly | Destination host | Destination host, if source fragmentation used |

Path MTU Discovery helps the sender determine the largest packet that can traverse the path. TCP MSS is selected to keep segments within the expected path MTU. IPv4 fragments travel independently; losing one prevents reassembly of the original packet.

## 9.4 Diagnostic tools — P1/P2

| Tool | Use |
|---|---|
| `ping` | Reachability, round-trip time, packet loss |
| `traceroute` | Inspect responding hops |
| `ipconfig` | Network-interface configuration; commonly Windows |
| `ifconfig` | Interface configuration; listed in source notes for Linux/Unix systems |
| `nslookup` | Query DNS and investigate name-resolution issues |
| `netstat` | Active connections, listening ports, routing tables, network statistics |
| Wireshark | Capture and inspect packet details |

## 9.5 Systematic troubleshooting: Wi-Fi connected, websites do not open — P1

Troubleshoot from the device outward. Use each test to narrow the fault domain.

| Order | Test | What the result suggests |
|---:|---|---|
| 1 | Confirm SSID, signal, association; test another device | One device failing suggests device-specific cause; several failing suggests shared infrastructure/upstream |
| 2 | Inspect IP, subnet/prefix, gateway, DNS | `169.254.x.x` commonly indicates DHCP did not supply an IPv4 address; missing/incorrect gateway points to DHCP/configuration |
| 3 | Test default gateway | Failure suggests local wireless, addressing, DHCP, AP/router, isolation, or filtering issue; ping failure alone is not proof |
| 4 | Test known public IP | Success suggests basic routing beyond LAN works; failure points toward router/firewall/WAN/upstream/ISP |
| 5 | Resolve a domain | Public IP works but names fail: investigate DNS settings, reachability, filtering, or service outage |
| 6 | Try another browser/app; inspect captive portal, proxy, VPN, firewall, endpoint security | Only one browser failing suggests browser-specific issue; all apps failing suggests system-wide controls |

**Shortcuts:**

- One device fails → inspect its IP config, VPN/proxy, security controls, and applications.
- Several devices fail → inspect AP, router/firewall, WAN, DNS service, or ISP.
- Gateway unreachable → focus on local network.
- Gateway reachable, public IP fails → focus on WAN/upstream routing.
- Public IP works, DNS fails → focus on DNS.
- IP and DNS work, websites fail → inspect captive portal, proxy/VPN, firewall/security policy, browser.

## 9.6 QoS, load balancing, SDN, and cloud networking — P2

- **QoS:** manages/prioritises traffic so important applications receive suitable treatment; can manage bandwidth, latency, and packet loss across traffic classes.
- **Load balancing:** distributes incoming requests across multiple servers; improves utilisation/throughput and can improve availability.
- **Network virtualisation:** creates logical networks decoupled from physical hardware.
- **SDN:** separates the **control plane** (decides where traffic should go) from the **data plane** (forwards traffic), making network behaviour more programmable and centrally manageable.
- **Cloud networking:** cloud-managed resources such as virtual networks, load balancers, and connectivity services.

---

# 10. Network security

## 10.1 Firewalls — P1

A firewall monitors and controls incoming/outgoing network traffic according to configured rules.

| Type | Main idea |
|---|---|
| Packet-filtering | Filters using header information such as addresses and ports |
| Stateful inspection | Tracks connection state when deciding whether traffic is allowed |
| Proxy/application firewall | Acts as intermediary and can inspect application traffic |
| Next-generation firewall | Combines traditional firewalling with additional inspection/security features |

## 10.2 VPN vs proxy — P1

- **Proxy:** forwards requests for a particular application or traffic type; can be used for filtering, caching, or as an intermediary.
- **VPN:** creates a protected encrypted tunnel over a public/untrusted network; commonly used for secure remote access. Exact covered traffic depends on configuration.

A proxy does not inherently encrypt all device traffic; a VPN protects traffic within its tunnel.

## 10.3 Authentication, authorisation, least privilege — P1

- **Authentication (AuthN):** verifies who a user or device is.
- **Authorisation (AuthZ):** determines what the authenticated identity may access or do.
- **Principle of Least Privilege (PoLP):** gives each user/application/system only permissions needed for essential tasks.

## 10.4 Defense in depth — P2

Use multiple complementary controls so that if one fails or is bypassed, others still provide protection. Examples include firewalls, access controls, segmentation, encryption, intrusion detection/prevention, and regular security review.

## 10.5 Symmetric vs asymmetric cryptography — P1

| Symmetric | Asymmetric |
|---|---|
| Same shared secret key encrypts/decrypts | Related public/private key pair |
| Efficient for bulk data | Useful for identity, signatures, and key establishment |
| Secure key distribution is an important challenge | Public key can be shared; private key must be protected |

Plaintext is original readable data; ciphertext is encrypted data; decryption recovers original data with the appropriate key. Do not say asymmetric cryptography is simply “more secure”; the techniques solve different problems and are commonly combined.

## 10.6 IDS, IPS, and NAC — P2

- **IDS:** monitors network traffic/system events for suspicious activity and alerts.
- **IPS:** can detect suspicious activity and take action, such as blocking traffic.
- **NAC:** enforces which users/devices may connect; may authenticate and check device compliance.
- **802.1X:** port-based network-access authentication; can be part of a NAC deployment.
- NAC systems may integrate endpoint posture checks and VLAN/segmentation policies.

## 10.7 Vulnerability assessment vs penetration testing — P2

| Vulnerability assessment | Penetration testing |
|---|---|
| Identifies/prioritises weaknesses and misconfigurations | Authorised, controlled simulation to test whether weaknesses can be exploited and their impact |
| Often automated scanning plus analysis | Controlled testing and human analysis |
| Broad inventory of known weaknesses | Demonstrates how weaknesses may combine or be exploited |

## 10.8 Threats and mitigations — P1/P2

| Threat | High-level meaning | Mitigation themes |
|---|---|---|
| DoS/DDoS | Attempts to make service unavailable through excessive traffic/requests | Filtering, rate limits, DDoS protection, capacity planning |
| Man-in-the-Middle | Intercepts or alters communication | TLS, certificate validation, secure channels |
| Malware | Malicious software compromises device/system | Endpoint protection, patching, user education |
| Phishing | Tricks users into revealing information or unsafe actions | Awareness, email filtering, MFA |
| SQL injection | Exploits unsafe handling of database input | Parameterised queries, input handling, secure coding, testing |
| XSS | Causes untrusted script to run in user's browser | Context-aware output encoding, input handling, secure coding, testing |

SQL injection and XSS are web-application vulnerabilities; DoS/DDoS and MitM describe other categories of threat. They are not all attacks at the same network layer.

## 10.9 DDoS mitigation — P2

A DDoS attempts to make a service unavailable through traffic or requests from multiple sources. Use layered mitigation:

| Layer | Controls / purpose |
|---|---|
| Upstream | ISP/cloud/traffic-scrubbing filters volumetric traffic before the Internet link saturates |
| Edge | DDoS provider, CDN, reverse proxy, distributed edge |
| Origin | Restrict direct origin access to intended entry points |
| Network/connection | Connection controls, rate limits, network ACLs, source validation where within organisational control |
| Application | WAF, bot management, request validation, endpoint-specific limits |
| Resilience | Redundant connectivity, load balancing, service capacity, protected/redundant authoritative DNS |
| Operations | Monitor health and maintain/test a response runbook |

**Key design point:** filter as far upstream as possible. Once a volumetric event saturates the organisation's Internet link, an on-premises firewall cannot restore that bandwidth. Tune limits so legitimate users are not unnecessarily blocked.

## 10.10 Wireless security — P2

Use WPA2-AES or WPA3, strong unique credentials, updated firmware, guest-network separation, segmentation, and monitoring. Hiding SSID/MAC filtering are not strong security controls.

---

# 11. Architecture, availability, and incident response

## 11.1 Connect multiple branch offices securely — P2

**Interview answer:** Give each branch a separate, non-overlapping subnet. Connect sites through a suitable secure WAN/VPN architecture. Route between the distinct IP networks, use VLANs/STP inside local Layer 2 domains where appropriate, provide redundant devices and links for critical paths, and test failover.

Design checklist:

1. Allocate distinct subnets to branches (source example: `192.168.1.0/24`, `192.168.2.0/24`, `192.168.3.0/24`).
2. Choose secure inter-site WAN/VPN connectivity.
3. Configure routes and predictable failover.
4. Use STP where redundant Ethernet paths could create Layer 2 loops.
5. Add independent routers, links, power, and service instances where needed.
6. Apply access controls, segmentation, encryption, and monitoring.
7. Test routing, policy, and failover rather than assuming redundancy works.

## 11.2 Single Point of Failure (SPOF) — P1

A SPOF is a component, link, service, or dependency whose failure makes a network service unavailable because there is no effective redundant component or alternate path.

Examples: one edge router/firewall, one core switch, one Internet/WAN uplink, one DNS service, or one power source. Redundancy must be independent: two devices sharing the same power source or upstream link may still have a hidden SPOF.

## 11.3 Respond to a suspected network security breach — P2

Follow the organisation's incident-response plan:

1. **Validate and triage:** correlate alerts/logs/endpoint findings; confirm incident, severity, scope, affected systems/accounts/segments.
2. **Contain:** isolate affected hosts or segments, disable compromised accounts/credentials, block malicious indicators, preserve critical services where safe.
3. **Preserve and investigate:** retain relevant logs, packet captures, endpoint telemetry, timestamps, and evidence; determine entry point, persistence, movement, and data impact.
4. **Eradicate:** remove malicious artefacts, close exploited weaknesses, patch, rotate credentials/keys, and correct misconfigurations.
5. **Recover and monitor:** restore from known-good sources or rebuild; validate integrity/security; reconnect in a controlled way; increase monitoring.
6. **Communicate and learn:** follow escalation and notification obligations; review timeline, impact, decisions, and root cause; improve detection, segmentation, access controls, backups, patching, and runbooks.

**Recall:** validate → contain → preserve/investigate → eradicate → recover/monitor → communicate/review.

---

# 12. Supporting facts to retain

These are useful interview facts but should not displace time spent on P1 concepts.

## Port reference

| Port | Protocol/service | Note |
|---:|---|---|
| 20 | FTP data | Traditional FTP |
| 21 | FTP control | Traditional FTP |
| 22 | SSH | Secure remote access |
| 23 | Telnet | Plain-text remote terminal |
| 25 | SMTP | Email sending/server transfer |
| 53 | DNS | UDP and TCP |
| 67 | DHCP server | UDP |
| 68 | DHCP client | UDP |
| 80 | HTTP | Web without TLS |
| 443 | HTTPS | Common HTTP/1.1 and HTTP/2 over TLS; HTTP/3 uses QUIC over UDP |

## Numbers and sequences

| Item | Value |
|---|---|
| OSI layers | 7 |
| Common TCP/IP model | 4 layers |
| IPv4 address | 32 bits |
| IPv6 address | 128 bits |
| IPv4 header | 20–60 bytes |
| IPv6 base header | 40 bytes |
| Ethernet MAC address | Commonly 48 bits |
| Port | 16 bits; 0–65535 |
| Well-known ports | 0–1023 |
| `/24` | 8 host bits; 256 total; 254 conventional usable |
| `/26` | 6 host bits; 64 total; 62 conventional usable |
| `/26` mask | `255.255.255.192` |
| TCP minimum header | 20 bytes; variable length |
| UDP header | 8 bytes; fixed length |
| RIP | 15 maximum usable hops; 16 means unreachable |
| DHCP | Discover → Offer → Request → Acknowledge |
| TCP setup | SYN → SYN-ACK → ACK |
| Typical TCP close | FIN → ACK → FIN → ACK |

## Common comparisons

| Compare | Core distinction |
|---|---|
| OSI vs TCP/IP | Seven-layer reference model vs common four-layer Internet model |
| Hub vs switch vs router | Repeat signals vs forward by MAC vs route by IP |
| Layer 2 vs Layer 3 switch | MAC forwarding vs MAC forwarding plus IP routing |
| MAC vs IP | Local-link delivery vs logical routing across networks |
| IPv4 vs IPv6 | 32-bit vs 128-bit; different resolution, broadcast, fragmentation behaviour |
| TCP vs UDP | Reliable ordered stream vs datagrams without built-in delivery guarantees |
| Flow vs congestion control | Protect receiver vs respond to network congestion |
| Bandwidth vs latency | Capacity vs delay |
| Bandwidth vs throughput | Maximum capacity vs actual successful transfer rate |
| DNS vs DHCP | Resolve names vs assign network configuration |
| NAT vs PAT | Address translation vs address-and-port translation |
| HTTP vs HTTPS | HTTP without TLS vs HTTP protected by TLS |
| POP3 vs IMAP | Download-oriented access vs server-based synchronisation |
| Telnet vs SSH | Plain-text vs encrypted remote access |
| Proxy vs VPN | Application/request intermediary vs encrypted network tunnel |
| AuthN vs AuthZ | Identity vs permissions |
| Symmetric vs asymmetric | Shared secret vs public/private key pair |
| IDS vs IPS | Detect/alert vs detect/can prevent |
| Access vs trunk port | One VLAN vs multiple VLANs |
| Vulnerability assessment vs penetration test | Identify weaknesses vs test exploitability under authorisation |

---

# 13. Gaps and accuracy guardrails

## Open item retained from the supplied notes

- **Session vs socket:** the source describes the OSI Session layer and sockets separately, but does not provide a direct comparison. Treat this as a study gap; do not claim they are interchangeable.

## Do not make these common mistakes

1. NAT is broader than PAT; many devices sharing one public IPv4 address is the common PAT/NAPT case.
2. STP prevents Layer 2 loops; use routing for inter-site IP connectivity.
3. STP failover is not guaranteed to be interruption-free; convergence depends on design/version.
4. Data Link technologies commonly detect frame errors, but retransmission is not a universal guarantee.
5. TCP provides reliable ordered delivery; UDP does not provide those guarantees by itself.
6. SSL is obsolete; refer to TLS for modern secure communication.
7. IPv6 routers do not fragment transit packets; the source host handles fragmentation when needed.
8. MAC addresses are for local-link delivery, not end-to-end Internet addressing.
9. OSI Session and Presentation layers are conceptual responsibilities, not necessarily separate modern Internet stack components.
10. SQL injection and XSS are application vulnerabilities; they are not the same category as volumetric DDoS or MitM.
11. Symmetric and asymmetric cryptography solve different problems; do not describe one as universally “more secure.”
12. Hiding an SSID and MAC filtering are not strong Wi-Fi security controls.
