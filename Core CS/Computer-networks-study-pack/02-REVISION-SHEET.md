# Computer Networks — Rapid Revision Sheet

> Designed for a 10–15 minute review. Use the core guide for explanations; use this sheet to retrieve the key structure and facts.

## 1. The end-to-end request path

```text
Application wants remote service
        ↓
DNS: hostname → IP (unless cached)
        ↓
Routing table: choose longest-prefix match / next hop
        ↓
ARP (IPv4) or Neighbor Discovery (IPv6): resolve local next-hop address if needed
        ↓
Transport: TCP or QUIC over UDP (depending on protocol)
        ↓
TLS for HTTPS (unless secure connection reused)
        ↓
HTTP request → server/edge/proxy/load balancer/application
        ↓
Response → browser/application processes data
```

**Must say clearly:** the IP packet targets the final destination; the local Ethernet frame targets the next hop. At a routed hop, the link-layer frame changes.

## 2. OSI in one glance

| Layer | Name | Main idea | PDU / association |
|---:|---|---|---|
| 7 | Application | Application network services | Data; HTTP, DNS |
| 6 | Presentation | Representation/encoding/compression | Data |
| 5 | Session | Dialog management | Data |
| 4 | Transport | Process delivery, ports, reliability where provided | TCP segment / UDP datagram |
| 3 | Network | IP addressing and routing | Packet |
| 2 | Data Link | Frames and local MAC delivery | Frame |
| 1 | Physical | Signals and bits | Bits |

TCP/IP: Application · Transport · Internet · Link.

**Encapsulation:** data → segment/datagram → packet → frame → bits. Receiver de-encapsulates in reverse.

## 3. Local network facts

- Hub = repeats signals (L1).
- Switch = forwards frames using destination MAC (L2).
- Router = forwards packets using destination IP and routing table (L3).
- Switch learns **source MAC**; forwards using **destination MAC**.
- Unknown unicast and broadcast are flooded within the VLAN, except the incoming port.
- IP = logical routing across networks; MAC = local-link delivery.
- Remote destination? First frame goes to **default gateway MAC**, while IP destination stays remote.
- ARP resolves IPv4 next-hop to MAC; IPv6 uses Neighbor Discovery.
- VLAN separates L2 broadcast domains; access port = one VLAN; trunk = multiple VLANs (usually 802.1Q).
- STP prevents L2 loops; it does not replace routing.

## 4. IP and subnetting

### Private IPv4 ranges

| CIDR | Range |
|---|---|
| `10.0.0.0/8` | `10.0.0.0` – `10.255.255.255` |
| `172.16.0.0/12` | `172.16.0.0` – `172.31.255.255` |
| `192.168.0.0/16` | `192.168.0.0` – `192.168.255.255` |

### Fast subnet method

- Host bits = `32 − prefix`.
- Total = `2^(host bits)`.
- Conventional usable IPv4 hosts = total − 2.
- Block size in changing octet = `256 − mask octet`.

| Prefix | Host bits | Total | Conventional usable |
|---|---:|---:|---:|
| `/24` | 8 | 256 | 254 |
| `/26` | 6 | 64 | 62 |

`/26` mask = `255.255.255.192`, block size = 64.

`192.168.10.70/26` → network `.64`, broadcast `.127`, usable `.65`–`.126`.

### IPv4 vs IPv6

- IPv4 = 32-bit; IPv6 = 128-bit.
- IPv4 uses ARP; IPv6 uses Neighbor Discovery (ICMPv6).
- IPv6 has no broadcast.
- IPv6 routers do not fragment transit packets; source handles fragmentation.
- IPv4 header 20–60 bytes; IPv6 base header 40 bytes.

## 5. DNS, DHCP, NAT/PAT

**DNS:** cache → root → TLD → authoritative → answer/cache.

- A = IPv4; AAAA = IPv6; CNAME = alias; TTL = cache retention time.
- DNS commonly uses UDP 53; TCP 53 is also used when needed.
- DNS resolves names; DHCP assigns configuration.

**DHCP DORA:** Discover → Offer → Request → Acknowledge.

- UDP 67 = server; UDP 68 = client.
- May supply IP, mask, gateway, DNS, lease duration/options.

**NAT vs PAT:**

- NAT = changes IP address information.
- PAT = changes IP and transport ports; lets multiple private devices/flows share one public IPv4 address.
- PAT uses a translation table to direct replies.
- NAT/PAT is not a firewall replacement.

## 6. Transport and sockets

| TCP | UDP |
|---|---|
| Connection-oriented | Connectionless |
| Reliable ordered byte stream | Independent datagrams |
| Retransmission/ACKs | No built-in retransmission |
| Flow + congestion control | Neither built in |
| Variable header, min 20 B | Fixed 8 B header |

TCP setup: `SYN → SYN-ACK → ACK`.

Typical graceful close: `FIN → ACK → FIN → ACK`.

TCP reliability: sequence numbers → ACKs → detect loss → retransmit → buffer/reorder.

- Flow control protects receiver buffers.
- Congestion control responds to network congestion.
- IP identifies host/interface; port identifies transport endpoint; socket is application communication endpoint.
- TCP connection five-tuple: protocol, source IP, source port, destination IP, destination port.
- Port range 0–65535; well-known 0–1023.

## 7. Web and security

- HTTP = request/response; conventional port 80.
- HTTPS = HTTP over TLS; conventional port 443 for HTTP/1.1 and HTTP/2.
- TLS: validate certificate/hostname/chain → establish shared keys → encrypt and integrity-protect traffic.
- HTTPS protects traffic to the authenticated server endpoint; it does not prove the site is honest or secure after data arrives.
- HTTP methods: GET retrieve; POST submit/create/process; PUT replace/update; PATCH partial update; DELETE remove.
- Statuses: 200 OK, 201 Created, 301 permanent redirect, 400 bad request, 401 unauthenticated/unauthorised request, 404 not found, 500 server error.

## 8. Ports to memorise

| Port | Service | Transport/detail |
|---:|---|---|
| 20 | FTP data | Traditional FTP |
| 21 | FTP control | Traditional FTP |
| 22 | SSH | Secure remote access |
| 23 | Telnet | Plain-text remote access |
| 25 | SMTP | Email sending/transfer |
| 53 | DNS | UDP and TCP |
| 67 | DHCP server | UDP |
| 68 | DHCP client | UDP |
| 80 | HTTP | Web without TLS |
| 443 | HTTPS | Common HTTPS; HTTP/3 uses QUIC over UDP |

## 9. Troubleshooting order

**Wi-Fi → IP configuration → gateway → public IP → DNS → browser/proxy/VPN/firewall.**

- `ping`: ICMP reachability/RTT/loss; failure alone is not conclusive.
- `traceroute`: increasing TTL/Hop Limit; `*` means no expected reply, not proof that a router is down.
- `nslookup`: DNS.
- `ipconfig` / `ifconfig`: interface settings.
- `netstat`: connections/listeners/routes/statistics.
- Wireshark: packet capture and inspection.
- `169.254.x.x` commonly means DHCP did not provide IPv4 configuration.

**MTU:** largest packet a link can carry without fragmentation. IPv4 may fragment if allowed; IPv6 routers do not fragment transit packets. PMTUD and TCP MSS help fit packets to path MTU.

## 10. Security and system design

- Firewall: enforce traffic rules; stateful firewall tracks connection state.
- VPN: protected encrypted tunnel; proxy: application/request intermediary.
- AuthN = who; AuthZ = what allowed; least privilege = minimum required permissions.
- IDS detects/alerts; IPS detects and can block.
- NAC controls which users/devices connect; 802.1X supports port-based authentication.
- Vulnerability assessment finds/prioritises weaknesses; penetration testing tests exploitability under authorisation.
- DDoS: filter upstream before link saturation; use edge/CDN, origin restrictions, application rate limits, resilience, monitoring/runbooks.
- SPOF: one failure can interrupt service; add independent redundancy and test failover.
- Incident response: validate → contain → preserve/investigate → eradicate → recover/monitor → review.

## 11. Final self-check

Without notes, explain:

1. What happens after a browser enters an HTTPS URL?
2. Why does a remote destination use the gateway's MAC but retain the remote IP?
3. How do DNS and DHCP differ?
4. How does TCP provide ordered reliable delivery?
5. What does TLS prove, and what does it not prove?
6. How would you isolate “public IP works, hostname fails”?
7. Why can't an on-prem firewall solve a link already saturated by volumetric DDoS traffic?
