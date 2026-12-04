# Computer Networks Interview Notes

**Audience:** Software engineers and developers  
**Coverage:** Questions 11–25 from the supplied notes  
**Purpose:** Interview preparation, concept learning, and spaced revision

> These notes reorganize the supplied material. They retain its topic coverage and technical framing while removing repeated wording and diagram-placeholder text. Questions 1–10 were not present in the source.

## How to use these notes

1. **Understand:** Read the *Interview answer* and *How it works* sections. Focus on cause and effect, not memorizing sentences.
2. **Speak:** Explain each interview answer aloud in 30–60 seconds, in your own words.
3. **Retrieve:** Hide the answer and use the *Quick recall* line or self-test prompts.
4. **Review:** Before an interview, revise the comparison tables, protocol numbers, and troubleshooting sequences.

A useful answer pattern is: **definition → mechanism → important distinction or limitation → practical example**.

## Contents

### Addressing and network configuration
- [11. IPv4 subnetting](#11-ipv4-subnetting)
- [12. DHCP DORA](#12-dhcp-dora)

### Routing and packet delivery
- [13. Direct delivery vs. default gateway](#13-direct-delivery-vs-default-gateway)
- [14. Traceroute](#14-traceroute)
- [15. MTU and oversized packets](#15-mtu-and-oversized-packets)

### Transport layer
- [16. TCP vs. UDP](#16-tcp-vs-udp)
- [17. TCP three-way handshake](#17-tcp-three-way-handshake)
- [18. TCP reliability and ordering](#18-tcp-reliability-and-ordering)
- [19. Ports and sockets](#19-ports-and-sockets)

### DNS, HTTPS, and browser networking
- [20. DNS resolution](#20-dns-resolution)
- [21. HTTPS and TLS](#21-https-and-tls)
- [22. What happens after entering a URL?](#22-what-happens-after-entering-a-url)

### Troubleshooting and security
- [23. Wi-Fi connected, but websites do not open](#23-wi-fi-connected-but-websites-do-not-open)
- [24. Responding to a suspected network breach](#24-responding-to-a-suspected-network-breach)
- [25. Defending against DDoS attacks](#25-defending-against-ddos-attacks)

### Revision
- [One-line recall sheet](#one-line-recall-sheet)
- [Numbers and protocol facts](#numbers-and-protocol-facts)
- [Self-test prompts](#self-test-prompts)

---

# Addressing and network configuration

## 11. IPv4 subnetting

**Question:** For `192.168.10.70/26`, calculate the network address, broadcast address, and number of usable host addresses.

### Interview answer

For `192.168.10.70/26`:

- **Network address:** `192.168.10.64`
- **Broadcast address:** `192.168.10.127`
- **Usable host range:** `192.168.10.65`–`192.168.10.126`
- **Usable host count:** `62`

### How to work it out

1. A `/26` prefix uses 26 bits for the network and leaves **6 host bits**.
2. The subnet mask is `255.255.255.192`.
3. Total addresses: `2^6 = 64`.
4. The block size in the last octet is `256 - 192 = 64`. The ranges are `0–63`, `64–127`, `128–191`, and `192–255`.
5. Since `70` falls in `64–127`, the subnet is `192.168.10.64/26`.
6. The first address is the network address and the last is the broadcast address. In a conventional IPv4 subnet, the remaining 62 addresses are usable by hosts.

**Quick recall:** `/26` → 6 host bits → 64 total addresses → 62 usable. `.70` belongs to the `.64–.127` block.

---

## 12. DHCP DORA

**Question:** Explain the DHCP DORA process.

### Interview answer

DHCP DORA is the four-message IPv4 process through which a client obtains an IP address and network configuration: **Discover, Offer, Request, Acknowledge**. The client discovers available DHCP servers, receives an offer, requests one offer, and receives an acknowledgment confirming the lease.

### How it works

| Step | Message | What happens |
|---|---|---|
| 1. Discover | `DHCPDISCOVER` | The client looks for DHCP servers. This is typically broadcast because the client may not yet have a usable IP address or know the server. |
| 2. Offer | `DHCPOFFER` | A server proposes an IP address and may include configuration options and lease duration. |
| 3. Request | `DHCPREQUEST` | The client selects an offer. During the initial exchange, this is commonly broadcast so the selected server is identified and other servers can withdraw their offers. |
| 4. Acknowledge | `DHCPACK` | The selected server confirms the lease and configuration. The client configures the address and normally attempts renewal before the lease expires. |

DHCP can provide an IPv4 address, subnet mask, default gateway, DNS server information, and lease duration.

**Ports:** DHCP servers listen on UDP `67`; clients use UDP `68`.

**Quick recall:** **DORA = Discover → Offer → Request → Acknowledge.** The address is leased, not assigned permanently.

---

# Routing and packet delivery

## 13. Direct delivery vs. default gateway

**Question:** How does a host decide whether to send a packet directly or through the default gateway?

### Interview answer

A host looks up the destination IP address in its routing table and selects the most specific matching route. If that route is on-link, the host resolves the destination host’s link-layer address and sends directly. If the route specifies a next-hop router, the host sends the frame to that router while keeping the final destination IP in the packet. The default gateway is the next hop used by the default route when no more-specific route matches.

### How it works

- **Route lookup comes first.** The host does not decide only by comparing its own IP address with the destination. It consults the routing table. The usual selection rule is the **longest matching prefix**; route preference or metrics can resolve ties between equally specific routes.
- **Direct/on-link route:** The host sends on the selected interface and resolves the destination host’s link-layer address. IPv4 commonly uses **ARP**; IPv6 uses **Neighbor Discovery**.
- **Route through a router:** The host resolves the next-hop router’s link-layer address and sends the local frame to that router. It does not resolve the remote destination host’s link-layer address.
- **The IP destination stays the same.** On the first link, the frame is addressed to the router, but the IP packet is still addressed to the final destination.
- **Default gateway:** This is the next-hop router for the default route, commonly represented by a prefix length of zero. A more-specific route can send traffic through another router or directly through another interface instead.

### Direct vs. routed delivery

| | Direct/on-link | Through a router |
|---|---|---|
| Selected route | Directly connected/on-link route | Route with a next-hop router |
| Local frame destination | Destination host’s link-layer address | Next-hop router’s link-layer address |
| IP packet destination | Final destination host | Final destination host |

**Quick recall:** **The routing table decides.** The frame’s destination may be the next-hop router; the IP packet’s destination remains the final host.

---

## 14. Traceroute

**Question:** How does traceroute discover the path followed by a packet?

### Interview answer

Traceroute sends probe packets with progressively increasing IPv4 **TTL** values or IPv6 **Hop Limits**. Each router decrements the value while forwarding. When it expires, the router normally drops the probe and returns an ICMP **Time Exceeded** message. Traceroute uses the reply’s source address to identify the responding hop and measures round-trip time. It repeats with larger values until the destination responds or the maximum hop count is reached.

### How it works

1. Send a probe with TTL/Hop Limit `1`. The first router normally expires it and may return ICMP Time Exceeded.
2. Send another probe with value `2`. The first router forwards it; the second router normally expires it.
3. Continue with `3`, `4`, and higher values to reveal successive **responding** hops.
4. The source address of each ICMP reply is shown as the hop address. The measured delay is an approximate round-trip time.

**Destination response depends on probe type:** traditional UDP traceroute commonly receives ICMP Port Unreachable; ICMP Echo probes can receive Echo Reply; TCP-based probes may receive a TCP response. Common probe types are UDP, ICMP Echo Request, and TCP, and networks/firewalls may handle them differently.

### Limitations

- A timeout or `*` means no expected reply arrived in time; it does **not** prove the router or path is down.
- A router may suppress or rate-limit ICMP Time Exceeded messages, or a firewall may filter probes or replies.
- Traceroute shows devices that respond to its probes, not necessarily every forwarding device.
- The return path for ICMP replies may differ from the forward path taken by the probes.

**Quick recall:** **Increase TTL/Hop Limit one step at a time; expired probes reveal responding hops through ICMP Time Exceeded.** A missing reply is inconclusive.

---

## 15. MTU and oversized packets

**Question:** What happens when an IP packet is larger than the network MTU?

### Interview answer

The **Maximum Transmission Unit (MTU)** is the largest IP packet a link can carry without fragmentation. If a packet is too large for the next link, IPv4 may fragment it when fragmentation is allowed; if the DF flag is set, the router drops it and typically returns an ICMP fragmentation-needed message. IPv6 routers never fragment transit packets: they drop an oversized packet and send ICMPv6 Packet Too Big. The sender then needs to reduce packet size, commonly through Path MTU Discovery and a suitable TCP MSS.

### IPv4 vs. IPv6

| | IPv4 | IPv6 |
|---|---|---|
| Oversized transit packet | A source or router may fragment it if DF is not set. | A router does not fragment it. |
| If the router cannot forward it as-is | With DF set, it drops it and typically sends ICMP Destination Unreachable with a fragmentation-needed indication. | It drops it and sends ICMPv6 Packet Too Big. |
| Who can fragment? | Source or router, when permitted | Source only; routers do not fragment transit packets |
| Reassembly | Destination host | Destination host, if source fragmentation was used |

### Important details

- Links along a path may have different MTUs, so a packet that fits one link may be too large for a later link.
- IPv4 fragments are forwarded independently and reassembled by the destination. Losing any fragment prevents reassembly of the original packet.
- IPv6 source fragmentation uses an IPv6 Fragment extension header; routers do not perform transit fragmentation.
- **Path MTU Discovery (PMTUD)** helps the sender determine the largest packet that can traverse the path, using ICMP or ICMPv6 too-large notifications.
- TCP selects a **Maximum Segment Size (MSS)** intended to keep segments within the expected path MTU.

**Quick recall:** **IPv4:** fragmentation may be allowed unless DF is set. **IPv6:** routers never fragment; they send Packet Too Big so the source can send smaller packets.

---

# Transport layer

## 16. TCP vs. UDP

**Question:** Compare TCP and UDP.

### Interview answer

TCP is connection-oriented and provides reliable, in-order delivery of a byte stream, with flow control and congestion control. UDP is connectionless and sends independent datagrams without built-in delivery, ordering, retransmission, flow-control, or congestion-control guarantees. TCP fits applications that need dependable ordered data; UDP fits applications that value independent messages or timely delivery and can tolerate loss or implement their own reliability.

### Comparison

| Basis | TCP | UDP |
|---|---|---|
| Connection model | Connection-oriented; establishes a connection before data transfer | Connectionless; sends datagrams without establishing a transport connection |
| Data model | Ordered byte stream; application message boundaries are not preserved | Independent datagrams; message boundaries are preserved |
| Reliability/order | Mechanisms for reliable, in-order byte delivery | No built-in delivery or ordering guarantee |
| Loss recovery | Retransmits data when loss is detected | No built-in retransmission |
| Flow control | Yes | Not built in |
| Congestion control | Yes | Not built in |
| Header size | Variable; minimum 20 bytes | Fixed 8 bytes |

### Choosing between them

- **TCP examples:** file transfer, remote login, email transport, and many web applications.
- **UDP examples:** some DNS exchanges, voice/video traffic, and online gaming.
- Both use checksums for error detection. UDP checksum behavior differs by IP version: it is optional in IPv4 and required in IPv6.
- UDP does not automatically mean lower latency. It avoids TCP’s connection setup and built-in retransmission/in-order delivery behavior, but actual latency depends on network and application design.

**Quick recall:** **TCP = reliable ordered byte stream + flow/congestion control. UDP = independent datagrams + minimal built-in guarantees.**

---

## 17. TCP three-way handshake

**Question:** Why does TCP use a three-way handshake to establish a connection?

### Interview answer

TCP uses a three-way handshake so both endpoints establish connection state, exchange and acknowledge each other’s initial sequence numbers, and confirm that communication works in both directions. The final ACK matters because the server must know that the client received the server’s SYN and initial sequence number before the connection is considered established.

### The three messages

```text
Client                              Server
  | -------- SYN -------------------> |
  | <----- SYN + ACK ---------------- |
  | -------- ACK -------------------> |
  |                                   |
  |        Connection established     |
```

- **SYN:** The active opener sends its initial sequence number.
- **SYN-ACK:** The other endpoint acknowledges the client’s SYN and sends its own SYN with its initial sequence number.
- **ACK:** The active opener acknowledges the server’s SYN, confirming receipt of the server’s sequence information.

Each endpoint chooses its own initial sequence number; they are not the same.

### Why three messages are needed

After sending SYN-ACK, the server knows the client’s SYN reached it. It does not yet know whether the client received the server’s SYN and sequence number. The third message confirms that receipt, allowing the server to enter the established state only after the client has acknowledged the server’s SYN.

The exchange also helps TCP distinguish a current connection attempt from delayed or duplicate segments from an earlier attempt. A stale SYN alone cannot complete a new connection.

**Quick recall:** **SYN → SYN-ACK → ACK.** Both sides learn and acknowledge the other side’s initial sequence number; the final ACK confirms the client received the server’s SYN.

---

## 18. TCP reliability and ordering

**Question:** How does TCP provide reliable and ordered data delivery?

### Interview answer

TCP numbers bytes in the stream using sequence numbers. The receiver acknowledges received bytes, detects gaps and corrupted segments, and the sender retransmits data that is not acknowledged. Out-of-order data can be buffered until missing earlier bytes arrive; TCP delivers the byte stream to the application in sequence order.

### Mechanisms

1. **Sequence numbers:** Identify each byte’s position, allowing the receiver to detect missing ranges and duplicates.
2. **Acknowledgments:** The receiver acknowledges the next byte it expects. A cumulative ACK confirms receipt of all preceding bytes.
3. **Retransmission:** The sender infers loss when an acknowledgment does not arrive before the retransmission timeout or when duplicate-ACK patterns indicate a gap, then retransmits missing/unacknowledged data.
4. **Buffering and ordering:** Data received beyond a gap may be buffered. The application receives only the contiguous byte stream in order.
5. **Checksum:** A segment that fails checksum validation is discarded. The missing acknowledgment can lead to retransmission.
6. **Duplicate detection:** Sequence numbers let the receiver recognize retransmitted or duplicate data so the same bytes are not delivered twice.
7. **Selective Acknowledgment (SACK):** When supported by both endpoints, it can report received noncontiguous byte ranges in addition to cumulative acknowledgment.

### Do not confuse these controls

- **Reliability:** Sequence numbers, acknowledgments, checksums, buffering, and retransmission help deliver the correct bytes in order.
- **Flow control:** The receiver-advertised window limits unacknowledged data in flight so the sender does not overrun the receiver’s buffer.
- **Congestion control:** Adjusts sending behavior in response to perceived network congestion.

**Quick recall:** **Sequence → acknowledge → detect loss → retransmit → buffer/reorder.** Flow control protects the receiver; congestion control responds to the network.

---

## 19. Ports and sockets

**Question:** How do ports and sockets allow multiple applications to use the same IP address?

### Interview answer

An IP address gets a packet to the correct host or interface, but it does not identify the receiving application. The transport protocol and destination port let the operating system deliver TCP or UDP data to the appropriate application endpoint. A socket is the operating-system communication endpoint used by an application. Different protocol-and-port combinations allow multiple services to share one IP address, while TCP connection identifiers allow many clients to connect to the same listening service.

### Key concepts

- **IP address:** Identifies the destination host or interface for IP routing.
- **Port:** Identifies a transport-layer service endpoint on that host. TCP port `443` and UDP port `443` are distinct because they use different transport protocols.
- **Socket:** The operating-system abstraction an application uses to send or receive data.
- **Demultiplexing:** The OS examines the transport protocol and destination port and delivers data to the matching socket.

Examples from the source notes:

- Web service: TCP `443`
- Remote-access service: TCP `22`
- DNS: port `53` over UDP, TCP, or both

Two applications generally cannot both exclusively bind the same local IP address, transport protocol, and port simultaneously. Operating systems may support controlled sharing, but the behavior is implementation-specific.

### How many TCP connections can use one server port?

A TCP connection is normally identified by a **five-tuple**:

`(protocol, source IP, source port, destination IP, destination port)`

This allows multiple simultaneous client connections to reach the same server IP and listening port. The server has a listening socket, and each accepted connection has its own connected socket and communication state.

**Quick recall:** **IP gets data to the host; protocol + port gets it to the service; socket is the application’s communication endpoint.** TCP connections are distinguished by the five-tuple.

---

# DNS, HTTPS, and browser networking

## 20. DNS resolution

**Question:** How does DNS resolve a domain name into an IP address?

### Interview answer

A client asks a recursive DNS resolver for the record associated with a domain name, commonly an **A** record for IPv4 or an **AAAA** record for IPv6. The resolver checks its cache first. On a cache miss, it follows DNS delegation through the root servers, the relevant top-level-domain (TLD) servers, and the domain’s authoritative name servers. It returns the result to the client and caches eligible data according to its TTL.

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

### What each server does

| Component | Responsibility |
|---|---|
| Recursive resolver | Performs lookup on the client’s behalf; commonly provided by an organization, ISP, router, or public DNS provider |
| Root server | Refers the resolver to the appropriate TLD servers |
| TLD server | Refers the resolver to the domain’s authoritative name servers |
| Authoritative server | Supplies the domain’s DNS data, such as A, AAAA, or CNAME records |

### Records, caching, and transport

- **A:** IPv4 address.
- **AAAA:** IPv6 address.
- **CNAME:** Alias to another name; the resolver follows the target as needed.
- **TTL:** Determines how long cacheable DNS data can be retained.
- **Transport:** Traditional DNS commonly uses UDP port `53`. TCP port `53` is also used when needed, including zone transfers and responses that cannot be handled over UDP.

The application, operating system, or resolver may already have a usable cached answer; in that case, the full external lookup is unnecessary.

**Quick recall:** **Cache → root → TLD → authoritative → answer/cache.** A = IPv4, AAAA = IPv6, CNAME = alias, TTL = cache lifetime.

---

## 21. HTTPS and TLS

**Question:** How does HTTPS secure communication between a browser and a server?

### Interview answer

HTTPS is HTTP carried over **TLS**. TLS authenticates the server, establishes shared session keys, encrypts HTTP data, and detects tampering in transit. During the TLS handshake, the browser validates the server’s certificate. The browser and server then use derived symmetric keys to protect requests and responses.

### Connection and security flow

1. **Establish transport:** HTTP/1.1 and HTTP/2 commonly use TCP. HTTP/3 uses QUIC over UDP and incorporates TLS handshake functionality.
2. **Present certificate:** The server sends a certificate containing its public key and identity information.
3. **Validate identity:** The browser checks that the certificate chains to a trusted certificate authority, is valid for the requested hostname, and is within its validity period.
4. **Prove private-key possession:** The server proves it possesses the private key corresponding to the certificate as part of the handshake.
5. **Agree on keys:** The peers negotiate TLS parameters and perform key agreement. They derive shared session keys rather than sending the final keys directly over the network.
6. **Protect HTTP data:** Symmetric cryptography protects requests and responses. Encryption provides confidentiality; authenticated encryption or equivalent integrity protection detects alteration, injection, or forged records.

Ephemeral key exchange can provide **forward secrecy**: compromise of the server’s long-term private key does not normally reveal past sessions.

### What HTTPS does not guarantee

HTTPS protects data in transit between the browser and the authenticated server endpoint. It does not prove that the website operator is honest, that the site has no vulnerabilities, or that data remains protected after the server receives it. TLS client-certificate authentication is possible, but is not normally used for standard web browsing.

**Quick recall:** **HTTPS = HTTP + TLS.** Certificate validation authenticates the server; key agreement derives session keys; symmetric cryptography protects the traffic.

---

## 22. What happens after entering a URL?

**Question:** What happens in the network after a user enters a URL in a browser?

### Interview answer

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

If needed, DNS obtains one or more IP addresses. The selected address may belong to the origin server, a CDN, or another intermediary. The host consults its routing table to choose a next hop, commonly the default gateway for off-network destinations. On Ethernet or Wi-Fi, it resolves the next hop’s link-layer address when needed. Routers forward packets toward the destination; NAT may occur at a network boundary but is not required for every connection.

**3. Establish transport, secure it, and send HTTP**

- HTTP/1.1 and HTTP/2 commonly use TCP.
- HTTP/3 uses QUIC over UDP and incorporates transport security.
- HTTPS uses TLS to authenticate the server and negotiate encryption keys.
- The HTTP request contains a method, target path, headers, applicable cookies, and an optional body.

A permitted existing connection may be reused rather than creating a new one.

**4. Process the response and render**

A CDN, reverse proxy, load balancer, application server, cache, or database may participate in handling the request. The response includes an HTTP status code, headers, and a body. When HTML arrives, the browser parses it and discovers stylesheets, scripts, images, fonts, and other resources. It fetches resources as needed, applies CSS, runs JavaScript, calculates layout, paints, and displays the page. Loading and rendering can overlap; later scripts or responses can update the page after its initial display.

**Quick recall:** **Parse → cache → DNS → route → TCP/QUIC → TLS → HTTP → response/resources → render.** Caching and connection reuse can skip work.

---

# Troubleshooting and security

## 23. Wi-Fi connected, but websites do not open

**Question:** A computer is connected to Wi-Fi but cannot open any website. How would you troubleshoot it step by step?

### Interview answer

I would troubleshoot from the device outward and use each test to isolate the failing layer. First, confirm the Wi-Fi association and check whether other devices on the same network can browse. Then inspect the computer’s IP address, subnet mask, default gateway, and DNS settings. Test the local gateway, then a known public IP address, and finally DNS resolution. If those work, investigate web-specific causes such as a captive portal, proxy, VPN, firewall, endpoint-security policy, or browser settings. If multiple devices are affected, focus on the access point, router/firewall, WAN, DNS service, or ISP rather than only the computer.

### Troubleshooting sequence

| Step | Test | What the result suggests |
|---|---|---|
| 1. Scope the issue | Confirm the correct SSID, signal, and Wi-Fi association. Check another device on the same Wi-Fi. | One device failing suggests a device-specific issue. Multiple devices failing suggests shared network or upstream infrastructure. |
| 2. Check IP configuration | Inspect IP address, subnet/prefix, default gateway, and DNS servers. | An IPv4 `169.254.x.x` address commonly means DHCP did not provide an address. Missing/incorrect address or gateway points to DHCP or local configuration. |
| 3. Test the gateway | Test reachability to the default gateway. | Failure suggests wireless-link, addressing, DHCP, access-point, router, isolation, or local-filtering issues. A failed ping alone is not conclusive because ICMP may be blocked. |
| 4. Test public IP connectivity | Try a known public IP address. | Success suggests basic routing beyond the local network is working. Failure points toward router/firewall, WAN, upstream routing, or ISP. |
| 5. Test DNS | Resolve a domain name and check the configured DNS service. | Public IP works but names fail: investigate DNS settings, reachability, filtering, or service outage. Use another resolver only if policy permits. |
| 6. Check web-specific causes | Try another browser/application; inspect captive portal, proxy, VPN, firewall, endpoint security, extensions, and browser settings. | If one browser fails, investigate that browser. If all applications fail despite network tests passing, inspect system-wide proxy, VPN, security, or policy controls. |

### Fault-isolation shortcuts

- **Only one device fails:** Start with its IP configuration, security controls, VPN/proxy, and applications.
- **Several devices fail:** Start with the access point, router/firewall, WAN link, DNS service, or ISP.
- **Gateway unreachable:** Focus on the local network.
- **Gateway reachable, public IP fails:** Focus on Internet routing/WAN/upstream.
- **Public IP works, DNS fails:** Focus on DNS.
- **IP and DNS work, websites fail:** Focus on captive portal, proxy/VPN, firewall/security policy, or browser.

**Quick recall:** **Wi-Fi association → IP config → gateway → public IP → DNS → browser/proxy/VPN/security.** Test in this order to isolate the layer.

---

## 24. Responding to a suspected network security breach

**Question:** How would you respond to a suspected network security breach?

### Interview answer

I would follow the organization’s incident-response plan: validate and triage the alert, contain the threat, preserve evidence and determine scope, eradicate the cause, recover services safely, monitor for recurrence, meet communication obligations, and conduct a post-incident review.

### Response lifecycle

1. **Validate and triage:** Correlate alerts, logs, endpoint findings, and network activity. Confirm whether it is an incident, assess severity, identify affected systems/accounts/network segments, and activate the coordinated response process.
2. **Contain:** Limit further access, lateral movement, and damage while minimizing disruption and avoiding unnecessary evidence loss. Depending on the incident, isolate affected hosts or segments, block known malicious traffic, and restrict compromised accounts or access paths.
3. **Preserve evidence and determine scope:** Retain relevant logs, alerts, timestamps, packet captures, volatile data, and forensic images under approved procedures. Where feasible, collect volatile information before rebooting or rebuilding. Investigate the entry point, affected assets/accounts, privilege changes, persistence, lateral movement, and possible data access or exfiltration.
4. **Eradicate:** Remove malicious artifacts and persistence, revoke unauthorized access, patch exploited weaknesses, correct unsafe configurations, and rotate compromised credentials or secrets.
5. **Recover and monitor:** Restore from known-good sources or rebuild as needed. Validate integrity and security configuration, reconnect services in a controlled way, and increase monitoring of authentication, endpoint telemetry, network traffic, logs, and indicators of compromise.
6. **Communicate and learn:** Follow escalation procedures and involve appropriate technical, management, legal, and communications stakeholders. Handle external notifications, regulatory reporting, customer communication, and law-enforcement involvement according to obligations and policy. Review the timeline, impact, decisions, and root cause; improve detection, segmentation, access controls, backups, patching, and response procedures.

**Quick recall:** **Validate → contain → preserve/investigate → eradicate → recover/monitor → communicate/review.** Contain the threat, but preserve evidence and follow the incident-response plan.

---

## 25. Defending against DDoS attacks

**Question:** Explain how you would protect an organization against DDoS attacks.

### Interview answer

I would use layered DDoS protection: upstream mitigation, distributed edge capacity, connection and application controls, resilient infrastructure, continuous monitoring, and a tested incident-response plan. The key principle is to filter traffic as far upstream as possible. If a volumetric attack saturates the organization’s Internet link, an on-premises firewall cannot recover the bandwidth; ISP, cloud, or dedicated scrubbing protection is needed before traffic reaches that link. A CDN, reverse proxy, or distributed edge can absorb and filter traffic, while origin access should be restricted to prevent bypass. Rate limits, connection controls, a WAF, and bot management help protect application resources. Redundancy, monitoring, and a rehearsed DDoS runbook support recovery and coordination.

### Defense layers

| Layer | Controls | Purpose |
|---|---|---|
| Upstream | ISP, cloud, or dedicated traffic-scrubbing service | Filter volumetric attack traffic before it saturates the organization’s Internet connection. |
| Edge | DDoS-protection provider, CDN, reverse proxy, or Anycast-based edge | Distribute public traffic and forward permitted requests toward protected origins. |
| Origin protection | Restrict direct origin access to intended entry points and necessary sources/paths | Prevent attackers from bypassing the protected edge. |
| Network/connection | Suitable connection controls, rate limits, network ACLs, and source-address validation where within organizational/provider control | Protect connection state and reduce unwanted or spoofed traffic. |
| Application | WAF, bot management, request validation, and endpoint-specific rate limits | Detect abusive automation and suspicious or expensive HTTP(S) request patterns. |
| Resilience | Redundant Internet connectivity, load balancing, service capacity, and protected/redundant authoritative DNS | Reduce avoidable single points of failure. |
| Operations | Monitor traffic and service health; maintain and test a DDoS runbook | Detect attacks, coordinate mitigation, communicate, and recover. |

### Monitoring and operational readiness

Monitor bandwidth, traffic flows, connection counts, request rates, latency, error rates, and resource utilization. The runbook should define detection thresholds, decision ownership, escalation paths, provider contacts, mitigation actions, communications, and recovery steps. Test it regularly.

Rate limits and application policies must be tuned carefully so legitimate traffic is not unnecessarily blocked during traffic spikes.

**Quick recall:** **Filter upstream → absorb at the edge → protect the origin → rate-limit/app-filter → add redundancy → monitor and rehearse.** An on-premises firewall cannot fix an Internet link that is already saturated.

---

# Revision

## One-line recall sheet

| Q | Topic | Recall this |
|---:|---|---|
| 11 | `/26` subnetting | 6 host bits, 64 total, 62 usable; `.70` is in `.64–.127`. |
| 12 | DHCP | DORA = Discover, Offer, Request, Acknowledge; UDP 67 server / 68 client. |
| 13 | Direct vs. gateway | Routing-table lookup and longest-prefix match decide the next hop. |
| 14 | Traceroute | Increase TTL/Hop Limit; expired probes trigger ICMP Time Exceeded. |
| 15 | MTU | IPv4 may fragment; IPv6 routers do not fragment transit packets. |
| 16 | TCP vs. UDP | TCP is a reliable ordered byte stream; UDP is independent datagrams. |
| 17 | Handshake | SYN → SYN-ACK → ACK; exchange and acknowledge both initial sequence numbers. |
| 18 | TCP reliability | Sequence numbers, ACKs, checksum, buffering, retransmission; flow and congestion control are distinct. |
| 19 | Ports/sockets | IP identifies host; protocol + port identifies service; TCP uses a five-tuple per connection. |
| 20 | DNS | Cache, root, TLD, authoritative; A/AAAA/CNAME and TTL. |
| 21 | HTTPS | HTTP over TLS: certificate validation, key agreement, encryption, integrity. |
| 22 | URL lifecycle | Parse/cache → DNS → route → transport/TLS → HTTP → response/resources → render. |
| 23 | Wi-Fi troubleshooting | IP → gateway → public IP → DNS → browser/proxy/VPN/security. |
| 24 | Incident response | Validate → contain → preserve/investigate → eradicate → recover/monitor → review. |
| 25 | DDoS defense | Upstream filtering, edge protection, origin controls, app limits, resilience, monitoring. |

## Numbers and protocol facts

| Fact | Value |
|---|---|
| `/26` host bits | 6 |
| `/26` total addresses | 64 |
| Conventional `/26` usable hosts | 62 |
| `/26` subnet mask | `255.255.255.192` |
| DHCP server/client ports | UDP `67` / UDP `68` |
| DNS | Port `53` over UDP and TCP |
| TCP minimum header | 20 bytes; variable length |
| UDP header | 8 bytes; fixed length |
| Remote-access example | TCP `22` |
| HTTPS example | TCP `443` for common HTTP/1.1 and HTTP/2 deployments |
| DNS records | A = IPv4; AAAA = IPv6; CNAME = alias |
| Traceroute mechanism | IPv4 TTL / IPv6 Hop Limit; ICMP Time Exceeded from responding hops |
| Oversized IPv6 packet | Router sends ICMPv6 Packet Too Big; source must adapt |

## Self-test prompts

Try answering these without looking at the notes. A strong revision session means explaining the *reasoning*, not just recalling the phrase.

1. For `192.168.10.70/26`, show how you determine the block and usable range.
2. What does each letter in DORA represent, and which UDP ports are used?
3. Why is a routing-table lookup more accurate than simply comparing source and destination IP subnets?
4. What does a `*` in traceroute mean, and what does it not prove?
5. Contrast IPv4 fragmentation with IPv6 router behavior when a packet exceeds the outgoing MTU.
6. Why is UDP not automatically lower-latency than TCP?
7. What does the third TCP handshake message confirm?
8. Explain cumulative ACKs, retransmission, flow control, and congestion control separately.
9. What is the TCP five-tuple, and why can many clients use the same server port?
10. Walk through an uncached DNS lookup and explain A, AAAA, CNAME, and TTL.
11. What does certificate validation establish in HTTPS, and what does HTTPS not guarantee?
12. Explain the URL-to-render process, including where caches and connection reuse can skip work.
13. A gateway responds, but public IP connectivity fails. Which fault domain would you investigate next?
14. What should happen before rebuilding a potentially compromised host, where feasible?
15. Why must volumetric DDoS mitigation happen upstream of a saturated Internet link?

## Suggested revision cadence

- **Day 1:** Read and understand all 15 topics; speak each interview answer aloud.
- **Day 2:** Recall the one-line sheet, then revisit only questions you could not explain.
- **Day 4:** Complete the self-test prompts without notes.
- **Day 7:** Do a mock interview: answer each question in 30–60 seconds, then expand only when asked.
- **Before the interview:** Review the numbers table and the troubleshooting / incident-response sequences.
