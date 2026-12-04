# OOP Interview Handbook — Java-Focused

> **Purpose:** a compact, technically precise reference for software engineers preparing for object-oriented programming interviews. Learn the model answers first, then use the comparison tables and rapid-recall section for spaced revision.
>
> **Scope:** Java is the primary language. C++ is mentioned only where it helps explain a contrast.

## How to use this guide

1. **Learn:** read Sections 1–6 and explain each answer aloud without looking.
2. **Test:** cover the answers and use the question headings as active-recall prompts.
3. **Deepen:** practise the follow-up questions. Interviewers often use them to check whether you understand the rule or have only memorised a definition.
4. **Revise:** use the rapid-fire bank for daily review and the 30-minute card immediately before an interview.

A strong interview answer usually follows this pattern: **definition → mechanism → practical example → trade-off or limitation**. Aim for 30–60 seconds, then expand only when asked.

---

## 1. OOP foundations

### 1.1 What is OOP, and why use it instead of plain functions?

**Model answer**

Object-oriented programming (OOP) structures a program around **objects** that combine state (data) with behaviour (methods). An object owns the data it manages and provides operations that preserve the rules around that data.

This is useful when a domain contains entities with identity, state, and behaviour. It can make responsibilities easier to locate, support reuse and extension, and keep implementation details behind clear interfaces. For example, a `BankAccount` can keep its balance private and expose `deposit()` and `withdraw()` methods that enforce business rules.

OOP is not automatically better than procedural or functional code. Plain functions are often simpler for stateless transformations. Choose the style that makes the responsibilities and dependencies easiest to understand and change.

**Likely follow-up — Give a concrete example.**

A `BankAccount` owns its balance. Callers cannot assign an arbitrary balance; they use `deposit()` and `withdraw()`, which validate the amount and preserve the account's invariants.

### 1.2 Class vs object

- **Class:** a type or blueprint that defines the state and behaviour its instances provide.
- **Object:** a runtime instance of a class, with its own identity and instance state.

Example: `Car` is a class; `myCar` is one object created from it.

### 1.3 What are the four pillars of OOP?

Use one example to explain all four. Consider a payment application:

| Pillar | Meaning | Payment-app example |
|---|---|---|
| **Encapsulation** | Keep state and the operations that protect it together; control access to the state. | `Wallet` keeps `balance` private and changes it only through validated methods. |
| **Abstraction** | Expose the essential capability while hiding implementation complexity. | A `PaymentMethod` interface exposes `pay()` without revealing gateway, UPI, or card-processing details. |
| **Inheritance** | Define a specialised type from a more general type; reuse or specialise its behaviour. | `UpiPayment` and `CardPayment` extend a shared base class when they genuinely share base behaviour. |
| **Polymorphism** | Use a common type while the actual object supplies the behaviour. | A `PaymentMethod` reference can refer to either `UpiPayment` or `CardPayment`; calling `pay()` invokes the implementation for the actual object. |

**Likely follow-up — Which pillar is most important?**

There is no universally most important pillar. Encapsulation and abstraction help protect boundaries; inheritance and polymorphism support specialisation and flexible dispatch. The right design uses the concepts that solve the problem without adding unnecessary complexity.

---

## 2. Encapsulation, abstraction, and type design

### 2.1 Abstraction vs encapsulation

**Model answer**

Both reduce what a caller needs to know, but they focus on different things:

- **Encapsulation** protects an object's state and invariants by controlling access to its internals. In Java, this commonly means private fields and public operations that validate changes.
- **Abstraction** exposes a useful contract while hiding implementation complexity. In Java, interfaces and abstract classes are common ways to express that contract.

A payment service can expose `pay()` as its abstraction while encapsulating credentials, retry counters, and internal state inside implementation classes.

**Memory hook:** encapsulation protects the inside; abstraction simplifies the outside view.

**Likely follow-up — Can one exist without the other?**

They are related but not identical. A type can hide its implementation behind a simple API without strongly protecting every piece of its own state; conversely, a class can make its fields private but still expose a low-level, complicated API. Good designs commonly use both.

### 2.2 Abstract class vs interface

**Model answer**

Choose an **abstract class** when related classes share implementation and possibly instance state, or when you need constructors and protected helper methods. A Java class can extend only one class.

Choose an **interface** when you want to define a capability or contract that different classes can implement. A class can implement multiple interfaces, which supports composing capabilities without multiple class inheritance.

**Rule of thumb:** shared base state and implementation → abstract class; shared capability or contract → interface.

**Likely follow-up — Why use abstract classes if interfaces have default methods?**

Since Java 8, interfaces can have default and static methods; since Java 9, they can also have private methods to share implementation within the interface. However, interfaces still cannot have per-object instance fields or constructors. Use an abstract class when shared instance state, constructor logic, or a single base-class relationship is important.

**Java interface facts to remember**

- Interface fields are implicitly `public static final` constants.
- Interfaces can declare abstract, default, static, and (since Java 9) private methods.
- Interfaces do not have constructors or per-instance fields.
- A class can implement multiple interfaces.

### 2.3 Why doesn't Java support multiple class inheritance?

**Model answer**

Java does not allow a class to extend multiple classes, which avoids ambiguity and complexity in cases such as the **diamond problem**. Imagine two parent classes inherit from the same base class and both provide a version of a method. A child inheriting from both paths would need a clear rule for which implementation and inherited state to use.

Java supports multiple interface implementation instead. Interfaces do not contribute per-object instance state or constructors. If two unrelated interfaces provide conflicting default methods, the implementing class must resolve the conflict by overriding the method.

**Likely follow-up — How does C++ handle the diamond problem?**

C++ supports multiple class inheritance. Virtual inheritance can ensure that a diamond-shaped hierarchy contains one shared base-class subobject, though method-name ambiguity may still need explicit resolution.

### 2.4 Association vs aggregation vs composition

These describe object relationships. The key distinction is **ownership and lifecycle**, not merely whether one object has a reference to another.

| Relationship | Meaning | Example |
|---|---|---|
| **Association** | A general relationship or collaboration; neither object owns the other's lifecycle. | A `Teacher` uses a `Whiteboard`. |
| **Aggregation** | A weak “has-a” relationship; the part can exist independently of the whole. | A `Department` has `Teacher` objects; teachers can remain when the department is reorganised. |
| **Composition** | A strong ownership relationship; the part's lifecycle is controlled by the whole in the domain model. | An `Order` owns its `OrderLine` items; deleting the order also removes those lines from the model. |

**Likely follow-up — What are the UML symbols?**

Aggregation uses a **hollow diamond**; composition uses a **filled diamond**. Ask whether the part can meaningfully exist independently of the whole. The answer depends on the domain model, not just the programming language.

---

## 3. Polymorphism, overloading, and method dispatch

### 3.1 Overloading vs overriding

**Model answer**

Both use the same method name, but they are different mechanisms:

- **Overloading:** methods in the same class (or inherited scope) have the same name but different parameter lists. The compiler selects the applicable overload using the declared types and arguments at compile time. This is commonly called compile-time polymorphism.
- **Overriding:** a subclass provides a compatible implementation of an inherited instance method with the same signature. At runtime, the implementation is selected according to the actual object's class. This is runtime polymorphism.

Overloading does not require inheritance; overriding does.

**Likely follow-up — Can return type alone distinguish overloaded methods?**

No. The parameter list must differ. Changing only the return type creates a duplicate method signature and does not form a valid overload.

### 3.2 When overriding, can you change the return type or access level?

**Model answer**

There are limits:

- **Return type:** an overriding method may use a *covariant return type* — a more specific reference type. For example, a parent method can return `Animal` while the override returns `Dog`. Primitive return types must match.
- **Access level:** the override may keep or widen access, but it cannot make the method less accessible. For example, `protected` can become `public`, but not `private`.
- **Parameters:** the method signature must remain compatible; changing the parameter list is overloading, not overriding.
- **Checked exceptions:** the override cannot add broader checked exceptions than the parent method allows. It may throw the same, narrower, or no checked exceptions. Unchecked exceptions are not restricted by this rule.

**Likely follow-up — Can an override throw a broader checked exception?**

No. Code using the parent type must still be safe when the actual object is a subclass. A broader checked exception would break that expectation.

### 3.3 How does runtime polymorphism work under the hood?

**Model answer**

Runtime polymorphism is implemented through **dynamic dispatch**. A common implementation technique is a virtual method table (vtable): method metadata lets the runtime locate the implementation corresponding to the actual object's class.

For example, if a parent-type reference points to a `Dog`, calling an overridden `speak()` method invokes `Dog.speak()`, not the parent's version. The actual object determines the overridden implementation.

A vtable is a useful conceptual model, not a requirement imposed by the Java language specification. Real runtimes can use different internal structures and optimisations, including devirtualisation and inlining.

**Likely follow-up — What is the performance cost?**

A traditional virtual call may involve indirection and can be harder to inline. Modern runtimes can optimise many calls, so do not claim every polymorphic call necessarily costs one extra pointer lookup. Prefer polymorphism for clear design; measure before optimising.

### 3.4 Static vs dynamic binding

**Model answer**

Binding is the process of determining which method implementation a call refers to.

- **Static (early) binding:** resolved by the compiler. Typical examples include overloaded methods and calls to static, private, or final methods, which cannot participate in normal overriding dispatch.
- **Dynamic (late) binding:** an overridable instance-method call is dispatched at runtime according to the actual object's class.

So, in the usual interview distinction, overloading is compile-time binding and overriding is runtime binding.

**Likely follow-up — Why are static and private methods not dynamically bound?**

A static method belongs to the class, not an instance, and a private method is not inherited as an overridable method. There is no subclass override to select at runtime.

### 3.5 Can you override static, private, or final methods?

**Model answer**

No — but for different reasons:

- **Static:** a subclass can declare a static method with the same signature, but this is **method hiding**, not overriding. The method selected depends on the compile-time type/class context.
- **Private:** a private method is not inherited as an overridable member. A same-named method in a subclass is a separate method.
- **Final:** a final instance method is explicitly prohibited from being overridden.

**Likely follow-up — What is method hiding?**

It is what happens when a subclass declares a static method with the same signature as an inherited static method. Selection is based on the type used to qualify the call, not the runtime object's class.

---

## 4. Java object behaviour and memory semantics

### 4.1 Why override `equals()` and `hashCode()` together?

**Model answer**

Every Java class inherits `equals()` and `hashCode()` from `Object`. The default `equals()` checks object identity. If a class overrides `equals()` to compare logical values, it must also implement `hashCode()` consistently.

The contract says: **if two objects are equal according to `equals()`, they must have the same hash code**. Hash-based collections such as `HashMap` and `HashSet` use the hash code to find a candidate bucket and `equals()` to identify the matching key. If equal objects produce different hash codes, lookups and duplicate detection can fail.

**Likely follow-up — Does the same hash code mean two objects are equal?**

No. Different objects can have the same hash code; this is a collision. `hashCode()` narrows the search, while `equals()` determines logical equality.

### 4.2 Is Java pass-by-value or pass-by-reference?

**Model answer**

Java is **always pass-by-value**.

- For a primitive, the copied value is the primitive value.
- For an object, the copied value is the reference to the object.

A method can mutate the object through its copied reference, so the caller can observe the changed object. But reassigning the parameter to point to a new object changes only the local copy of the reference; it does not reassign the caller's variable.

**Proof to explain aloud**

A method that runs `account.deposit(100)` changes the same account object the caller references. A method that runs `account = new BankAccount()` only changes its local parameter.

**Avoid saying:** “Java passes objects by reference.” The precise wording is: **Java passes the reference by value.**

### 4.3 Shallow copy vs deep copy

**Model answer**

A shallow copy creates a new outer object but copies references to the same nested objects. A deep copy also copies the relevant nested mutable objects, so the copies do not share that mutable state.

In Java, `Object.clone()` performs a shallow field copy by default. A class generally needs to implement `Cloneable` for `super.clone()` to succeed; otherwise `CloneNotSupportedException` is thrown. A deep clone must explicitly copy the mutable fields and, where needed, the objects they reference.

Often, a **copy constructor** or a dedicated copy/factory method is easier to understand and maintain than `clone()`.

**Likely follow-up — When is shallow copying safe?**

When shared referenced objects are immutable or intentionally shared. For example, sharing a `String` is safe because strings cannot be changed. Sharing a mutable list can cause changes through one copy to appear in the other.

### 4.4 How do you design an immutable class?

**Model answer**

A practical Java checklist:

1. Make the class `final` (a straightforward way to prevent subclasses from adding mutability).
2. Make fields `private` and `final`.
3. Initialise all required state in the constructor; do not provide setters.
4. Do not expose mutable internal objects. Make defensive copies on input and output.
5. Ensure the constructor does not let `this` escape before construction is complete.

For nested collections or objects, a shallow defensive copy may not be enough: copy mutable elements too, or store immutable representations. `String` is a familiar immutable type.

**Likely follow-up — Why are immutable objects useful in multithreaded code?**

Once safely constructed and safely published, an object's state cannot change, so multiple threads can share it without coordinating mutations to that state. Immutability removes a major source of race conditions; it does not excuse unsafe construction or unsafe publication.

---

## 5. Constructors, inheritance rules, and access control

### 5.1 What is a constructor?

A constructor is a special class member used to initialise a new object. In Java, it has the same name as the class and no return type. A constructor is not an ordinary method.

- **No-argument constructor:** a constructor that takes no parameters.
- **Parameterized constructor:** a constructor that accepts values to initialise the object.
- **Default constructor:** the no-argument constructor the compiler generates only when the class declares no constructor at all.

### 5.2 `this()` vs `super()` and constructor chaining

**Model answer**

- `this(...)` invokes another constructor in the same class. This is **constructor chaining** and helps centralise initialisation logic.
- `super(...)` invokes a constructor of the direct superclass. Parent construction must happen as part of creating the child object.
- If a constructor does not explicitly invoke another constructor, Java normally inserts a no-argument `super()` call. If the parent has no accessible no-argument constructor, the child must explicitly call an appropriate `super(arguments...)` constructor.
- A constructor cannot invoke both `this(...)` and `super(...)`; a `this(...)` chain eventually reaches a constructor that invokes the superclass constructor.

**Version note — Java 25:** older interview explanations say `this(...)` or `super(...)` must be the first statement. Java 25 introduced *flexible constructor bodies*: restricted statements that do not reference the object under construction may appear before an explicit constructor invocation. The key construction-order rules remain. For code targeting older Java releases, use the traditional first-statement rule.

**Likely follow-up — What if the parent has no no-argument constructor?**

The child must call an accessible parent constructor explicitly with `super(args...)`; otherwise the compiler-inserted `super()` has no matching constructor and compilation fails.

### 5.3 Can a constructor be inherited or overridden?

No. Constructors are not inherited and cannot be overridden. A subclass constructor can call a superclass constructor using `super(...)`.

### 5.4 What are Java access modifiers?

| Modifier | Accessible from |
|---|---|
| `private` | The declaring class (including its own nested-code access rules). |
| *(no modifier)* — package-private | Classes in the same package. |
| `protected` | Same package, and subclasses subject to Java's protected-access rules. |
| `public` | Anywhere the declaring type is accessible. |

Java calls the no-modifier level **package-private**. C++ has `private`, `protected`, and `public`, but no direct package-private equivalent.

### 5.5 Does Java have destructors?

Java does not have deterministic C++-style destructors. The garbage collector reclaims memory when objects are no longer reachable, but it does not provide a predictable time for releasing files, sockets, or other external resources.

Use `try`-with-resources and `AutoCloseable` (or explicit `close()` in a `finally` block) for deterministic resource cleanup.

### 5.6 Can you overload `main()`?

Yes. You can declare multiple methods named `main` with different parameter lists. The Java launcher starts from a recognised entry-point signature; the overloaded methods are ordinary methods unless explicitly called.

---

## 6. Design principles and patterns

### 6.1 Explain SOLID

SOLID is a set of five design principles that aim to make software easier to change, test, and extend.

| Principle | Interview-ready explanation |
|---|---|
| **S — Single Responsibility** | A class should have one responsibility and one main reason to change. |
| **O — Open/Closed** | Software entities should be open to extension but closed to routine modification. Add new behaviour without repeatedly changing stable, tested code. |
| **L — Liskov Substitution** | A subtype should be usable wherever its base type is expected without breaking the base type's behavioural promises. |
| **I — Interface Segregation** | Prefer small, focused interfaces over large interfaces that force clients to depend on methods they do not use. |
| **D — Dependency Inversion** | High-level policy should depend on abstractions, not directly on low-level implementation details. |

**Likely follow-up — Give an example of a violation.**

A `ReportService` that both parses input files and sends emails has two unrelated reasons to change. Separate parsing from notification so each component has one focused responsibility.

### 6.2 What does “composition over inheritance” mean?

**Model answer**

It means preferring to build behaviour by holding and collaborating with other objects (**has-a**) rather than creating deep inheritance hierarchies (**is-a**).

Inheritance can tightly couple a subclass to its parent's design and make changes high in a hierarchy affect many descendants. Composition lets a class delegate work to a collaborator, and that collaborator can often be replaced or configured independently — sometimes even at runtime.

Use inheritance when the subtype genuinely satisfies the base type's contract. Use composition when the relationship is about using a capability or delegating behaviour.

**Likely follow-up — Give an example.**

Instead of `GoldUser extends User extends Account`, give `User` a `Membership` strategy or policy object. A user's membership behaviour can then change without creating a subclass for every tier.

### 6.3 Is the Singleton pattern a good idea?

**Model answer**

Singleton guarantees one instance within its intended scope and provides a global access point. It can be appropriate for a genuinely shared resource, but it is easy to overuse.

The drawbacks are global mutable state, hidden dependencies, tighter coupling, and harder unit testing. Prefer dependency injection when a dependency should be replaceable or testable.

**Likely follow-up — How can you make a Java Singleton thread-safe?**

Two simple options are:

- **Enum singleton:** concise and robust, including built-in serialization handling.
- **Initialization-on-demand holder:** a static nested holder class whose instance is created when the holder is first used.

Java class initialization is thread-safe. These approaches avoid manually implementing double-checked locking in most ordinary cases. Remember that “one instance” is scoped to the relevant class loader; separate class loaders can load separate copies of a class.

### 6.4 Name three common design patterns

| Pattern | Purpose | Example use |
|---|---|---|
| **Factory** | Encapsulates object-creation decisions so callers need not choose concrete classes directly. | Select a parser based on file format. |
| **Observer** | Notifies registered subscribers when a subject or event source changes. | Notify listeners when an order status changes. |
| **Strategy** | Encapsulates interchangeable algorithms or behaviours behind a common contract. | Switch between shipping-cost or discount calculations. |

---

## 7. High-value comparison tables

Use these tables for quick contrast questions. The detailed explanations are in the sections above.

### 7.1 Overloading vs overriding

| Dimension | Overloading | Overriding |
|---|---|---|
| Method name | Same | Same |
| Parameters | Different | Same compatible signature |
| Relationship | Can occur in one class | Requires inheritance/implementation of an inherited instance method |
| Selection | Compile time | Runtime dynamic dispatch |
| Polymorphism label | Compile-time | Runtime |

### 7.2 Abstract class vs interface

| Dimension | Abstract class | Interface |
|---|---|---|
| Main purpose | Shared base and partial implementation | Contract/capability |
| Instance state | Yes | No |
| Constructor | Yes | No |
| Concrete methods | Yes | Yes: default, static, and private methods (with Java-version rules) |
| Inheritance count | A class extends one class | A class can implement multiple interfaces |
| Fields | Instance and static fields | Implicitly `public static final` constants |

### 7.3 Static vs dynamic binding

| Static / early binding | Dynamic / late binding |
|---|---|
| Resolved at compile time | Selected at runtime |
| Overloaded calls | Overridden instance-method calls |
| Static, private, and final methods in the usual interview classification | Normal overridable instance methods |
| Depends on declared types and compile-time context | Depends on actual object's class |

### 7.4 Shallow vs deep copy

| Shallow copy | Deep copy |
|---|---|
| New outer object | New outer object and copies of relevant nested objects |
| Nested references are shared | Nested mutable state is independent where copied |
| Usually cheaper and simpler | More work and can be expensive for large object graphs |
| Safe when sharing is intended or referenced values are immutable | Useful when independent mutable state is required |

### 7.5 Association vs aggregation vs composition

| Association | Aggregation | Composition |
|---|---|---|
| General collaboration | Weak has-a | Strong ownership has-a |
| No lifecycle ownership implied | Part can outlive whole | Whole controls part's lifecycle in the model |
| Teacher uses Whiteboard | Department has Teachers | Order owns OrderLines |
| UML: plain line | UML: hollow diamond | UML: filled diamond |

---

## 8. Rapid-fire question bank

Use this as an active-recall drill. Try to answer each prompt in one or two sentences before revealing the answer.

| # | Question | Quick answer |
|---:|---|---|
| 1 | What is OOP? | Organising software around objects that combine state and behaviour. |
| 2 | Class vs object? | A class defines a type; an object is a runtime instance of it. |
| 3 | Name the four pillars. | Encapsulation, abstraction, inheritance, and polymorphism. |
| 4 | What is encapsulation? | Protecting an object's state and invariants by controlling access to its data and operations. |
| 5 | What is abstraction? | Exposing an essential contract while hiding implementation complexity. |
| 6 | Abstraction vs encapsulation? | Abstraction simplifies the outside view; encapsulation protects the inside. |
| 7 | What is inheritance? | Deriving a specialised type from a base type to reuse or specialise behaviour. |
| 8 | What is polymorphism? | Using a common interface or method name for different behaviours; commonly overloading and overriding. |
| 9 | Overloading vs overriding? | Overloading changes the parameter list and resolves at compile time; overriding replaces inherited instance behaviour and dispatches at runtime. |
| 10 | Is overloading compile-time or runtime? | Compile-time. |
| 11 | What enables runtime polymorphism? | Dynamic dispatch of an overridable instance method based on the actual object. |
| 12 | What is a vtable? | A common implementation structure that helps dispatch virtual methods; not mandated by the Java specification. |
| 13 | Static vs dynamic binding? | Compile-time selection vs runtime dispatch. |
| 14 | Abstract class vs interface? | Abstract class supports shared state and implementation; interface defines a capability or contract that many classes can implement. |
| 15 | Can an interface contain method bodies? | Yes: default and static methods since Java 8, private methods since Java 9. |
| 16 | Can an abstract class be instantiated directly? | No. It must be subclassed, though it can have constructors and concrete methods. |
| 17 | What is the diamond problem? | Ambiguity in a multiple-inheritance hierarchy when the same base member is inherited through multiple paths. |
| 18 | How does Java avoid multiple-class-inheritance ambiguity? | A class extends only one class; conflicting interface default methods must be resolved. |
| 19 | Single vs multilevel inheritance? | Single: one direct parent; multilevel: a chain such as `C extends B extends A`. |
| 20 | What is a constructor? | A class member that initialises a new object; it has the class name and no return type. |
| 21 | Default vs parameterized constructor? | A default constructor is compiler-generated only when no constructor is declared; a parameterized constructor accepts arguments. |
| 22 | `this` vs `super`? | `this` refers to the current object/current class constructor; `super` accesses superclass behaviour or invokes its constructor. |
| 23 | Does Java have destructors? | No deterministic destructors; use `AutoCloseable` and try-with-resources for external resources. |
| 24 | Association vs aggregation vs composition? | General relationship; weak has-a where the part survives; strong has-a where the whole controls the part's lifecycle. |
| 25 | What are Java access levels? | `private`, package-private, `protected`, and `public`. |
| 26 | What is a static member? | A field or method associated with the class rather than each object. |
| 27 | Are static methods overridden? | No. A same-signature subclass static method hides the parent method. |
| 28 | Shallow vs deep copy? | Shallow copies the outer object but shares nested references; deep copy duplicates relevant nested objects. |
| 29 | What is method hiding? | A subclass static method with the same signature as a parent static method; selection is compile-time. |
| 30 | Can a constructor be inherited? | No. A child constructor can invoke a parent constructor with `super(...)`. |
| 31 | Can you override a final method? | No. `final` prevents overriding. |
| 32 | Can you overload `main()`? | Yes, but only a recognised launcher entry point is invoked automatically. |
| 33 | What is an abstract method? | A method declaration without an implementation in that type; a concrete subclass must implement it unless it remains abstract. |
| 34 | Expand SOLID. | Single Responsibility, Open/Closed, Liskov Substitution, Interface Segregation, Dependency Inversion. |
| 35 | What is SRP? | A class should have one responsibility and one main reason to change. |
| 36 | What is LSP? | A subtype must honour the behavioural expectations of its base type. |
| 37 | What is Singleton? | A pattern intended to provide one shared instance within a defined scope. |
| 38 | What is Factory? | A pattern that centralises or hides object-creation decisions. |
| 39 | What is Observer? | A pattern where subscribers are notified of events or state changes. |
| 40 | What is Strategy? | A pattern that makes an algorithm or behaviour interchangeable through composition. |
| 41 | Why composition over inheritance? | It reduces rigid hierarchies and lets behaviour be delegated or replaced independently. |
| 42 | Is Java pass-by-value or pass-by-reference? | Always pass-by-value; for objects, the copied value is the reference. |
| 43 | Why is multiple inheritance risky? | It can introduce ambiguity around inherited members and shared base state. |
| 44 | Why override `equals()` and `hashCode()` together? | Equal objects must have equal hash codes for hash-based collections to behave correctly. |
| 45 | Can equal hash codes prove objects are equal? | No. Hash collisions are allowed; `equals()` decides logical equality. |

---

## 9. The 30-minute revision card

Read only this section immediately before the interview.

### The four pillars

- **Encapsulation:** protect state and invariants; expose controlled operations.
- **Abstraction:** expose the essential contract; hide complexity.
- **Inheritance:** specialise a base type; use for genuine *is-a* relationships.
- **Polymorphism:** one contract, multiple implementations.

### The distinctions interviewers test

- Abstraction simplifies the outside view; encapsulation protects the inside.
- Overloading = compile-time selection; overriding = runtime dispatch.
- Static methods are hidden, not overridden.
- Java allows one superclass but multiple interfaces.
- Aggregation = part can survive independently; composition = whole owns the part's lifecycle.
- Java is always pass-by-value; object references are copied by value.
- `equals()` and `hashCode()` must obey the same equality contract.
- Shallow copy shares nested references; deep copy duplicates the relevant nested mutable state.

### Abstract class vs interface

- **Abstract class:** shared implementation and instance state; constructors allowed; a class extends one class.
- **Interface:** contract/capability; no instance state or constructors; a class can implement many.

### SOLID in five short cues

- **S:** one responsibility.
- **O:** extend without repeatedly modifying stable code.
- **L:** subtypes honour base-type promises.
- **I:** small, focused interfaces.
- **D:** depend on abstractions.

### Common traps

1. Calling overloading runtime polymorphism. It is compile-time selection.
2. Saying Java passes objects by reference. It passes the reference by value.
3. Saying static methods are overridden. They are hidden.
4. Saying equal hash codes mean equal objects. Collisions are possible.
5. Treating a vtable as a Java language guarantee. It is an implementation model.
6. Saying every statement before `super()` is illegal. Java 25 permits a restricted constructor prologue; older releases use the traditional rule.
7. Claiming immutability alone fixes unsafe construction or publication. Construct and publish immutable objects correctly.

### A 60-second closing summary

OOP models stateful domains with objects that combine data and behaviour. Encapsulation protects invariants; abstraction hides implementation complexity; inheritance models specialisation; polymorphism lets code depend on contracts rather than concrete classes. In Java, overloading is resolved at compile time and overriding uses runtime dispatch. Prefer interfaces for capabilities, abstract classes for shared state and implementation, and composition when behaviour should be replaceable. Follow SOLID to keep responsibilities and dependencies manageable.

---

## 10. Final self-check

Before calling a topic “learned,” verify that you can:

- [ ] Explain the concept without repeating the definition word-for-word.
- [ ] Give one realistic example from a software system.
- [ ] State one limitation, trade-off, or common misuse.
- [ ] Answer the likely follow-up without contradicting your main answer.
- [ ] Write a tiny Java example if the interviewer asks for code.

**Revision rhythm:** review the full answers once, then revisit missed rapid-fire questions the next day, three days later, and one week later. Spend more time explaining concepts aloud than rereading them silently.

---

## References for Java-version-sensitive details

- [Oracle Java SE 25 — Flexible Constructor Bodies](https://docs.oracle.com/en/java/javase/25/language/flexible-constructor-bodies.html)
- [Oracle Java SE 25 — Java Language Changes by Release](https://docs.oracle.com/en/java/javase/25/language/java-language-changes-release.html)
