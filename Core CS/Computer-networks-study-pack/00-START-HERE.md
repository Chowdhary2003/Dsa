# Computer Networks — Software Engineer Interview Study Pack

> Built from your supplied interview guide. The material has been reorganised and compressed for learning, interview delivery, long-term storage, and revision. No external research has been added.

## What is in this pack?

| File | Purpose | Use it when |
|---|---|---|
| `01-CORE-GUIDE.md` | The canonical set of notes, organised around real application communication | Learning a topic and building understanding |
| `02-REVISION-SHEET.md` | The highest-value facts, flows, comparisons, numbers, and ports | Daily review and the day before an interview |
| `03-INTERVIEW-DRILLS.md` | Scenario-based questions and a structured way to answer them | Practising out loud and connecting concepts |
| `04-ANKI-FLASHCARDS.csv` | Front/back cards with topic tags, ready for Anki or spreadsheet import | Active recall and spaced repetition |

Keep this folder as your **single source of truth**. Update the core guide first; derive cards and the revision sheet from it when you change a topic.

## Priority system

Priority is based on usefulness for a general software engineer/developer interview, not on how academically important a topic is.

- **P1 — Must explain:** likely to matter when building, calling, securing, or debugging software that communicates over a network.
- **P2 — Should understand:** useful supporting knowledge for backend, full-stack, infrastructure, and troubleshooting discussions.
- **P3 — Awareness:** retain the definition and one distinguishing fact; do not spend the same time here as P1 topics.

## The answer pattern: D-M-T-E

For most interview questions, use this sequence:

1. **Define** it in one sentence.
2. **Mechanism** — explain the minimum steps that make it work.
3. **Trade-off / distinction** — mention the important contrast or limitation.
4. **Example** — connect it to an API call, browser, server, LAN, or production incident.

Aim for a clear 30–60 second first answer. Stop when the question is answered. Add detail when the interviewer asks for it.

### Example: TCP vs UDP

“TCP provides a reliable, ordered byte stream between endpoints. It uses sequence numbers, acknowledgements, retransmission, flow control, and congestion control. UDP sends independent datagrams without built-in delivery or ordering guarantees. A web API commonly uses TCP through HTTP/1.1 or HTTP/2, while real-time media or some DNS traffic may use UDP. UDP is not automatically faster; the application and network conditions matter.”

## How to study one topic

1. Read only the **Interview answer** once.
2. Hide it. Explain the concept aloud in your own words.
3. Draw the mechanism or message flow from memory.
4. Answer the **check yourself** prompts without looking.
5. Do one developer scenario that uses the concept.
6. Create or review a flashcard only for facts you repeatedly forget.

Do not memorise whole paragraphs. Memorise the mental model, sequence, and distinctions; then explain naturally.

## Daily 30-minute routine

| Time | Activity |
|---:|---|
| 5 min | Review due flashcards; do not reveal the answer before attempting recall |
| 10 min | Learn or repair one weak concept from the core guide |
| 5 min | Draw one flow: DNS, DHCP, TCP handshake, TLS, routing, or URL lifecycle |
| 10 min | Answer 3–5 questions aloud, including one scenario |

## Spaced-repetition schedule

Use the first day you learn a topic as Day 0. Review it on **Day 1, 3, 7, 14, and 30**. Move a card forward only when you can answer it correctly without hints.

Suggested status:

- `NEW` — not studied yet
- `LEARNING` — answer is incomplete or needs hints
- `REVIEW` — mostly correct but slow or unclear
- `MATURE` — clear, accurate answer without notes

A useful rule: when you miss a card, explain the underlying concept and then try again later. Do not simply reread the answer several times.

## Recommended sequence

| Stage | Topics | Target outcome |
|---|---|---|
| 1 | OSI/TCP-IP, encapsulation, MAC vs IP, switching, ARP | Explain what happens to data as it leaves a machine |
| 2 | IPv4/IPv6, subnetting, default gateway, routing | Explain how a host finds the next hop |
| 3 | DNS, DHCP, NAT/PAT | Explain how a machine gets configuration and finds a service |
| 4 | TCP/UDP, handshake, reliability, ports, sockets | Explain how an application communicates with another process |
| 5 | HTTP, HTTPS, TLS, URL lifecycle, CDN | Explain a browser-to-backend request end to end |
| 6 | Troubleshooting, MTU, security, availability | Diagnose realistic software/network failures |
| 7 | Supporting topics and protocol trivia | Fill in gaps without over-investing |

## What to prioritise for software roles

Spend most of your time on the request path and debugging:

**DNS → route/next hop → local link → TCP or QUIC → TLS → HTTP → server → response.**

Be especially fluent in TCP vs UDP, ports/sockets, DNS, HTTP/HTTPS, TLS certificates, latency vs throughput, connection failures, and systematic troubleshooting. Know the OSI model, but use it as a diagnostic framework rather than treating memorisation as the goal.

## Important source gap

The source notes list “Session vs socket” as an unfinished comparison. This pack retains it as a question to complete rather than inventing an answer that was not in the source. Before an interview, prepare that distinction from a trusted networking reference or course material.
