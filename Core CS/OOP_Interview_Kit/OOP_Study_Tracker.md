---
title: OOP Study Tracker
tags: [oop, interview-preparation, study-plan, java]
format: spaced-revision
---

# OOP Study Tracker

Use this file as a working checklist. Update mastery only after answering without looking at the notes. See the [OOP Interview Playbook](OOP_Interview_Playbook_Optimized.md) for the full explanations and examples.

# 17. Study plan and progress tracker

## 17.1 Suggested study order

### Pass 1 — Core concepts

1. OOP definition; class vs. object.
2. Four pillars, especially abstraction vs. encapsulation.
3. Overloading vs. overriding.
4. Inheritance types and the diamond problem.
5. Abstract class vs. interface.
6. Association, aggregation, and composition.
7. Composition over inheritance.
8. Constructors, `this`, `super`, static members, and access modifiers.

### Pass 2 — Java language essentials

9. Pass-by-value.
10. `equals()` / `hashCode()` / `toString()`.
11. Shallow vs. deep copy and immutability.
12. Exceptions and try-with-resources.
13. Collections and complexity.
14. String immutability and the string pool.

### Pass 3 — Design and deeper topics

15. Dynamic dispatch and implementation concepts.
16. SOLID, cohesion, and coupling.
17. Common design patterns.
18. Java vs. C++ differences.

## 17.2 Seven-day study schedule

| Day | Focus | Output you should produce |
|---|---|---|
| **1** | OOP foundations + four pillars | Explain the pillars using one consistent example. |
| **2** | Inheritance + relationships + composition | Draw or describe class and object relationships; explain the diamond problem. |
| **3** | Polymorphism + method dispatch | Explain and code overloading, overriding, field hiding, and casting. |
| **4** | Constructors + interfaces + modifiers | Answer Java rule questions without notes. |
| **5** | Equality + copying + immutability + exceptions | Explain pass-by-value and trace object behaviour. |
| **6** | Collections + strings + design principles | Choose an appropriate collection and justify the choice. |
| **7** | Patterns + cross-language + mock interview | Complete the recall deck and a 30-minute mock interview. |

## 17.3 Spaced revision rhythm

| Review point | What to do |
|---|---|
| **First pass** | Understand the P1 topics and explain each aloud. |
| **After 1 day** | Re-answer missed prompts without looking. |
| **After 3 days** | Revisit weak topics and write/predict small code examples. |
| **After 7 days** | Run the full active-recall deck and do a short mock interview. |
| **Before interview** | Read [Section 15 — Rapid-revision sheet](OOP_Interview_Playbook_Optimized.md#15-rapid-revision-sheet), then explain the four pillars and key comparisons aloud. |

## 17.4 Topic progress tracker

Mark a topic only after testing yourself without looking at the answer. Use the mastery scale from Section 0: 0 = New, 1 = Familiar, 2 = Explain, 3 = Apply.

| Topic | Priority | Current level (0–3) | Next review | Notes / weak point |
|---|---:|---:|---|---|
| OOP, class, object | P1 |  |  |  |
| Four pillars | P1 |  |  |  |
| Abstraction vs. encapsulation | P1 |  |  |  |
| Inheritance + diamond problem | P1 |  |  |  |
| Association / aggregation / composition | P1 |  |  |  |
| Composition over inheritance | P1 |  |  |  |
| Overloading vs. overriding | P1 |  |  |  |
| Dynamic dispatch + field hiding | P1 |  |  |  |
| Abstract class vs. interface | P2 |  |  |  |
| Constructors + `this` / `super` | P2 |  |  |  |
| `static`, `final`, access modifiers | P2 |  |  |  |
| `==`, `equals()`, `hashCode()` | P2 |  |  |  |
| Pass-by-value | P2 |  |  |  |
| Shallow/deep copy + immutability | P2 |  |  |  |
| Exceptions + try-with-resources | P2 |  |  |  |
| GC + resource cleanup | P2 |  |  |  |
| Collections + complexity | P2 |  |  |  |
| String + builders | P2 |  |  |  |
| Cohesion, coupling, SOLID | P3 |  |  |  |
| Design patterns | P3 |  |  |  |
| Java vs. C++ / C# | P3 |  |  |  |

## 17.5 Topic mastery checklist

Before marking a topic as learned, confirm that you can:

- [ ] Define it in one or two sentences.
- [ ] Explain why it exists or what problem it solves.
- [ ] Give a small, realistic software example.
- [ ] Compare it with the closest commonly confused concept.
- [ ] State one limitation, trade-off, or language-specific caveat.
- [ ] Write or explain a small Java example without copying it.
- [ ] Answer one follow-up question without contradicting the main answer.

## 17.6 Final interview checklist

- [ ] I can explain all four OOP pillars with one coherent example.
- [ ] I can clearly distinguish abstraction from encapsulation.
- [ ] I can explain overloading, overriding, and dynamic dispatch.
- [ ] I know Java's inheritance, constructor, access-modifier, and `static`/`final` rules.
- [ ] I can explain pass-by-value, equality, hashing, and copying.
- [ ] I can discuss exceptions, resource cleanup, collections, and string immutability.
- [ ] I can explain composition, SOLID, cohesion, coupling, and common patterns.
- [ ] I can solve or explain the small code examples in Section 14.

## 17.7 60-second closing summary

OOP models stateful domains with objects that combine data and behaviour. Encapsulation protects invariants; abstraction hides implementation complexity; inheritance models specialisation; polymorphism lets code depend on contracts rather than concrete classes. In Java, overloading is resolved at compile time and overriding uses runtime dispatch. Prefer interfaces for capabilities, abstract classes for shared state and implementation, and composition when behaviour should be replaceable. Apply SOLID to keep responsibilities focused and dependencies manageable.

---

## Java-version-sensitive references

- [Oracle Java SE 25 — Flexible Constructor Bodies](https://docs.oracle.com/en/java/javase/25/language/flexible-constructor-bodies.html)
- [Oracle Java SE 25 — Java Language Changes by Release](https://docs.oracle.com/en/java/javase/25/language/java-language-changes-release.html)

---

## Maintenance notes

- Keep this file as the single source of truth for OOP interview preparation.
- When adding a new topic, add the full explanation in its chapter, one short definition in Section 15, and one recall card in Section 16.
- Put language-specific rules next to the concept and label the language explicitly.
- Prefer concise examples and trade-offs over adding duplicate questions.
- After a Java upgrade, review version-sensitive statements and references before relying on them in an interview.

## Review log

| Date | Topics tested | Cards missed / weak points | Next review |
|---|---|---|---|
|  |  |  |  |
|  |  |  |  |
|  |  |  |  |
|  |  |  |  |
