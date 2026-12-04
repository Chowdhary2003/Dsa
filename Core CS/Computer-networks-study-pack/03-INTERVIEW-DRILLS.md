# Computer Networks — Interview Drills for Software Engineers

> Practise aloud. Do not read a prepared paragraph. State your diagnosis or design, explain the reasoning, and mention what evidence you would collect.

## A. Explain-the-flow drills

### 1. A browser calls `https://api.example.com/users`. Walk through the request.

**A strong answer should cover:**

- Browser parses scheme, host, path, query, and other URL parts; checks cache/reusable connections.
- DNS resolution if no usable cached result.
- Route lookup and next-hop selection; ARP for IPv4 or Neighbor Discovery for IPv6 if needed.
- TCP for common HTTP/1.1 or HTTP/2; QUIC over UDP for HTTP/3.
- TLS certificate validation and session key establishment for HTTPS.
- HTTP request to selected endpoint; CDN/reverse proxy/load balancer/application may be involved.
- Response and referenced resources return; browser/application processes them.

**Common misses:** claiming DNS always queries root servers; saying the frame carries the final remote MAC; saying HTTPS means the site itself is trustworthy.

### 2. Explain what happens when a host sends data to a server outside its subnet.

**A strong answer should cover:**

- Host checks routing table and selects the most specific route.
- For a remote destination, it selects a next-hop router (usually default gateway).
- Host resolves the gateway's local link-layer address if needed.
- Ethernet frame targets gateway MAC; IP packet targets the remote server IP.
- Router forwards packet using its routing table and creates a new link-layer frame for the next hop.

### 3. Explain DNS resolution when the resolver has no cached answer.

**A strong answer should cover:**

- Client asks recursive resolver.
- Resolver checks cache.
- On a miss: root refers to TLD; TLD refers to authoritative server; authoritative server provides record.
- Resolver returns and caches eligible data based on TTL.
- A/AAAA/CNAME meanings.

### 4. Explain DHCP DORA.

**A strong answer should cover:** Discover → Offer → Request → Acknowledge; lease; IP/mask/gateway/DNS options; UDP 67 server and 68 client.

### 5. Explain TCP connection setup and reliable delivery.

**A strong answer should cover:** SYN/SYN-ACK/ACK; separate initial sequence numbers; sequence numbers/ACKs/checksum/retransmission/buffering; distinguish flow control from congestion control.

## B. Debugging scenarios

### 6. The application works when you call a server by IP, but not by hostname.

**Likely focus:** DNS resolution, configured resolver, stale/missing records, TTL/caching, filtering or DNS service reachability.

**How to reason:** test DNS resolution; check whether an IP-based request succeeds; compare configured DNS servers and returned records. Do not immediately blame the application server.

### 7. A laptop is connected to Wi-Fi, but cannot open websites. Other devices also fail.

**Likely focus:** shared infrastructure or upstream path.

**Sequence:** check association/signal → inspect IP configuration → test gateway → test public IP → test DNS → inspect captive portal/proxy/VPN/firewall. Since multiple devices fail, look first at AP/router/WAN/shared DNS/ISP rather than one browser.

### 8. A laptop cannot access the Internet, but other devices on the same Wi-Fi work.

**Likely focus:** device-specific configuration or controls.

Inspect IP address, subnet, gateway, DNS, VPN/proxy, endpoint firewall/security software, and browser/application behaviour.

### 9. The default gateway responds, but a public IP does not.

**Likely focus:** router/firewall WAN, upstream routing, ISP, or policy. Gateway reachability demonstrates only that the local next hop responded; it does not prove the Internet path is healthy.

### 10. A traceroute shows `* * *` at an intermediate hop.

**Strong answer:** it means the expected reply did not arrive in time. The router may suppress/rate-limit ICMP, a firewall may filter probes/replies, or the return path may differ. It does not prove the router/path is down.

### 11. Large requests fail or stall while small requests succeed.

**Investigate:** MTU/path MTU issues, fragmentation behaviour, ICMP Packet Too Big/fragmentation-needed handling, and TCP MSS. Explain IPv4 vs IPv6 router fragmentation behaviour.

### 12. A client connects to a server, but the application receives data in unexpected chunks.

**Strong answer:** TCP is a byte stream and does not preserve application message boundaries. The application protocol must frame/parse its own messages. This distinction matters when reading from a TCP socket.

### 13. HTTPS reports a certificate error.

**Investigate:** certificate validity period, hostname match, chain to a trusted CA, and whether the client has the right trust/configuration. Do not say that a certificate proves the website is benign.

## C. Design and security scenarios

### 14. Design connectivity for three branch offices.

**Cover:** non-overlapping subnets; secure WAN/VPN; routing between sites; local VLAN/STP scope; redundancy for links/devices/power; access control/segmentation/encryption/monitoring; tested failover.

### 15. Identify SPOFs in a simple production network.

Check edge router/firewall, core switch, Internet/WAN circuit, DNS service, power source, and dependencies shared by supposedly redundant components. Explain how to make redundancy independent and test it.

### 16. A service is under a large DDoS event.

**Cover:** identify/triage; upstream filtering before link saturation; CDN/edge protection; restrict direct origin access; application controls/rate limits; scale/resilience; monitor traffic/request/error/latency; use a runbook and avoid blocking legitimate traffic unnecessarily.

### 17. A suspected host compromise is detected.

**Cover:** validate/triage; contain; preserve evidence/logs; investigate scope and root cause; eradicate; recover from known-good state; monitor; communicate and improve controls. Follow the organisation's incident-response plan.

## D. Comparison drills

Answer each in no more than 45 seconds:

1. Bandwidth vs latency vs throughput.
2. OSI vs TCP/IP.
3. Hub vs switch vs router.
4. MAC vs IP.
5. ARP vs Neighbor Discovery.
6. Layer 2 vs Layer 3 switch.
7. Access vs trunk port.
8. IPv4 vs IPv6.
9. Static vs dynamic routing.
10. Distance vector vs link state.
11. DNS vs DHCP.
12. NAT vs PAT.
13. TCP vs UDP.
14. Reliability vs flow control vs congestion control.
15. Port vs socket.
16. HTTP vs HTTPS.
17. Symmetric vs asymmetric cryptography.
18. Proxy vs VPN.
19. Authentication vs authorisation.
20. IDS vs IPS.
21. Vulnerability assessment vs penetration testing.

## E. Self-scoring rubric

Score each answer from 0–2 in each category:

| Criterion | 0 | 1 | 2 |
|---|---|---|---|
| Accuracy | Incorrect or confused | Mostly right, one important gap | Accurate and precise |
| Structure | No clear order | Some structure | Definition → mechanism → distinction → example |
| Practical link | No developer context | Generic example | Relevant API/server/browser/debugging example |
| Concision | Rambling or incomplete | Slightly too long/short | Direct 30–60 second answer |

**8/8:** interview-ready. **6–7:** revise one weak point. **4–5:** revisit the mechanism. **0–3:** relearn the concept before drilling it again.
