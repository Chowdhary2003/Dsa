---
title: OOP Interview Playbook for Software Engineers
aliases:
  - OOP Interview Notes
  - Object-Oriented Programming Revision
  - Java OOP Handbook
tags:
  - interview-preparation
  - computer-science
  - oop
  - java
  - revision
audience: Software engineers and developers
primary_language: Java
other_languages: [C++, C#, Python]
format: learn-practise-revise
status: personal-study-reference
---

# OOP Interview Playbook

> **Goal:** Understand OOP, explain it clearly in interviews, apply it in code, and revise it quickly.
>
> **Primary language:** Java. C++, C#, and Python appear only where language differences matter.

This is a study system, not a script to memorise. Learn the idea, explain it in your own words, write a small example, and be ready to discuss one trade-off.

---

## Contents

- [0. How to use this playbook](#0-how-to-use-this-playbook)
- [1. OOP foundations](#1-oop-foundations)
- [2. The four pillars](#2-the-four-pillars)
- [3. Inheritance and object relationships](#3-inheritance-and-object-relationships)
- [4. Polymorphism and method dispatch](#4-polymorphism-and-method-dispatch)
- [5. Constructors and object lifecycle](#5-constructors-and-object-lifecycle)
- [6. Classes, interfaces, and Java modifiers](#6-classes-interfaces-and-java-modifiers)
- [7. Object semantics, copying, and immutability](#7-object-semantics-copying-and-immutability)
- [8. Exceptions, memory, and resource management](#8-exceptions-memory-and-resource-management)
- [9. Java collections](#9-java-collections)
- [10. Strings](#10-strings)
- [11. Design principles: cohesion, coupling, and SOLID](#11-design-principles-cohesion-coupling-and-solid)
- [12. Design patterns](#12-design-patterns)
- [13. Cross-language notes](#13-cross-language-notes)
- [14. Code and output drills](#14-code-and-output-drills)
- [15. Rapid-revision sheet](#15-rapid-revision-sheet)
- [16. Active-recall cards](#16-active-recall-cards)
- [17. Study plan and progress tracker](#17-study-plan-and-progress-tracker)

---

# 0. How to use this playbook

## Learning priorities

| Priority | Learn these topics | Interview standard |
|---|---|---|
| **P1 — Core OOP** | OOP foundations, four pillars, inheritance, composition, polymorphism, overloading vs. overriding | Explain without notes, give a software example, and handle follow-ups. |
| **P2 — Java essentials** | Constructors, interfaces, modifiers, object equality, pass-by-value, copying, immutability | State the exact rule and demonstrate it with a short example. |
| **P2 — Common Java APIs** | Exceptions, resource cleanup, collections, strings, garbage collection | Explain practical use cases, limitations, and common complexity. |
| **P3 — Design depth** | SOLID, coupling, cohesion, patterns, Java/C++ differences | Explain the trade-off and when you would or would not use it. |
| **Practice** | Output prediction, code exercises, active recall | Solve or explain without copying the answer. |

## The 4-part interview answer

For most conceptual questions, aim for a **30–60 second answer**:

1. **Define:** one precise sentence.
2. **Explain:** how it works or what problem it solves.
3. **Example:** use a small code example or realistic system.
4. **Qualify:** mention a limitation, trade-off, or language-specific rule.

**Example — “What is encapsulation?”**

“Encapsulation groups an object's state with the operations that manage it and controls access to that state. It helps preserve invariants and prevents callers from putting the object into an invalid state. For example, a `BankAccount` can keep `balance` private and expose validated `deposit()` and `withdraw()` methods. It is more than generating getters and setters; the public API should enforce the object's rules.”

## The learn–recall–apply loop

For each topic:

1. **Understand:** read the concise answer and trace the example.
2. **Recall:** hide the answer and explain the topic from its heading.
3. **Apply:** write a small implementation or predict output.
4. **Contrast:** explain the closest confusing concept.
5. **Review:** revisit weak topics after **1 day, 3 days, and 7 days**.

Spend more time retrieving the answer than rereading it. Fluency while looking at notes is not the same as being able to recall it in an interview.

## Topic mastery scale

Use this scale when tracking progress in Section 17:

| Level | Meaning |
|---|---|
| **0 — New** | I do not understand the concept yet. |
| **1 — Familiar** | I recognise it, but need notes to explain it. |
| **2 — Explain** | I can define it and give an example without notes. |
| **3 — Apply** | I can code it, compare it, and defend a design choice or trade-off. |

A topic is interview-ready at **Level 3**. Do not spend equal time on every topic: prioritise high-frequency Level 0–1 topics first.

---

# 1. OOP foundations

## 1.1 What is Object-Oriented Programming?

**Interview answer:** Object-Oriented Programming (OOP) is a programming paradigm that structures software around **objects** that combine **state** (data) and **behaviour** (methods or operations). Classes define types; objects are runtime instances of those types.

OOP models software as collaborating objects with responsibilities and relationships. It can be useful when a domain contains entities with identity, state, and behaviour. It does **not** mean every program must model a real-world object.

**Example:** A `BankAccount` owns state such as `balance` and exposes behaviour such as `deposit()` and `withdraw()`.

> **Terminology:** “OOPS” is common informal shorthand in interview searches. The standard term is **OOP — Object-Oriented Programming**.

## 1.2 Class vs. object

- **Class:** a type or blueprint defining the fields and methods its instances provide.
- **Object:** a particular runtime instance of a class, with its own identity and instance state.

| Class | Object |
|---|---|
| Defines structure and behaviour | Has actual state and uses the defined behaviour |
| A type / blueprint | A runtime instance |
| Example: `Car` | Example: `myCar`, one particular car |

```java
class Car {
    String model;

    void drive() {
        System.out.println(model + " is driving");
    }
}

Car car = new Car();
car.model = "Swift";
car.drive();
```

An object is commonly described by three characteristics:

- **State:** its current field or property values.
- **Behaviour:** the operations it can perform.
- **Identity:** what distinguishes one object from another, even when their field values are equal.

## 1.3 Method

A **method** is a function associated with a class or object. It defines an operation or behaviour. A class groups related data and methods; an individual method performs a particular task.

## 1.4 Why use OOP?

- **Modularity:** divide a system into components with clear responsibilities.
- **Encapsulation:** protect invariants and control access to internal state.
- **Reuse:** reuse behaviour through composition, interfaces, and inheritance.
- **Extensibility:** add implementations behind stable abstractions.
- **Maintainability and testability:** isolate responsibilities and dependencies.
- **Polymorphism:** work with different implementations through a common contract.

**Trade-off:** OOP does not automatically make code secure, reusable, or maintainable. Poor class boundaries, deep inheritance, unnecessary abstractions, and excessive indirection can make software harder to change.

## 1.5 Procedural programming vs. OOP

| Procedural approach | Object-oriented approach |
|---|---|
| Organises a program mainly around procedures or functions | Organises a program around objects and their collaborations |
| Data is often passed between functions or stored separately | Related data and behaviour can be grouped in objects |
| Reuse commonly comes from functions and modules | Reuse can come from functions, composition, interfaces, and inheritance |
| Often fits straightforward workflows and data transformations | Often fits domains with meaningful stateful entities and relationships |

Neither paradigm is universally better. Procedural code can be modular and reusable; OOP can be over-engineered. Choose the style that makes responsibilities and dependencies easiest to understand and change.

## 1.6 Four pillars and supporting building blocks

The four commonly taught pillars are **encapsulation, abstraction, inheritance, and polymorphism**. Classes, objects, fields, methods, message passing, and object relationships are supporting building blocks.

## 1.7 OOP history and language support

**Alan Kay** is commonly credited with coining the term “object-oriented” and is often called the father of OOP. The history is broader: Simula, Smalltalk, and the work of several researchers contributed to the paradigm.

Java, C++, C#, Python, Ruby, JavaScript, Scala, and PHP support object-oriented features. Many are multi-paradigm languages and also support procedural or functional styles. Simula is commonly cited as an early object-oriented language.

---

# 2. The four pillars

Use one domain example to connect all four pillars. Consider a payment application:

| Pillar | Meaning | Payment-app example |
|---|---|---|
| **Encapsulation** | Bundle state with operations and control access to preserve rules. | `Wallet` keeps `balance` private and changes it only through validated methods. |
| **Abstraction** | Expose essential capabilities while hiding implementation complexity. | `PaymentMethod` exposes `pay()` without revealing gateway or card-processing details. |
| **Inheritance** | Define a specialised type from a more general type. | `UpiPayment` extends a base payment class only if it genuinely satisfies that base type's contract. |
| **Polymorphism** | Use a common type while the actual object supplies the implementation. | A `PaymentMethod` reference can refer to `UpiPayment` or `CardPayment`; `pay()` dispatches to the actual implementation. |

## 2.1 Encapsulation — bundle state and control access

**Interview answer:** Encapsulation groups data and the methods that operate on it, while controlling how callers access or modify the object's internal state.

**Why it matters:** It protects invariants, reduces accidental misuse, and lets implementation details change without changing the public API.

```java
class BankAccount {
    private double balance;

    public void deposit(double amount) {
        if (amount <= 0) {
            throw new IllegalArgumentException("Amount must be positive");
        }
        balance += amount;
    }

    public double getBalance() {
        return balance;
    }
}
```

A caller cannot assign an arbitrary balance; it must use operations that preserve the account's rules.

**Common trap:** Encapsulation is not simply generating getters and setters. A setter that accepts every possible value may expose state without protecting its invariants.

## 2.2 Abstraction — expose essentials, hide implementation

**Interview answer:** Abstraction exposes the essential operations of a component while hiding implementation details that callers do not need to know.

**Why it matters:** Callers depend on a clear contract rather than implementation details, making implementations easier to replace.

```java
interface PaymentMethod {
    void pay(double amount);
}

class CardPayment implements PaymentMethod {
    @Override
    public void pay(double amount) {
        // Validate and process a card payment.
    }
}
```

A caller invokes `pay()` without knowing the payment processor's internal workflow. In Java, interfaces, abstract classes, and public APIs are common ways to express abstraction.

## 2.3 Inheritance — derive an “is-a” type

**Interview answer:** Inheritance lets a subclass derive accessible state and behaviour from a superclass, then specialise or extend it.

```java
class Animal {
    void eat() {
        System.out.println("Eating");
    }
}

class Dog extends Animal {
    void bark() {
        System.out.println("Barking");
    }
}
```

A `Dog` is an `Animal`, so it can use accessible behaviour defined by `Animal`.

Use inheritance when the subtype genuinely satisfies the parent's contract. Prefer composition when the relationship is “has-a” or inheritance would create tight coupling.

## 2.4 Polymorphism — one contract, different behaviour

**Interview answer:** Polymorphism allows code to use a common type or method contract while different implementations provide different behaviour.

```java
interface Animal {
    void speak();
}

class Dog implements Animal {
    public void speak() { System.out.println("Bark"); }
}

class Cat implements Animal {
    public void speak() { System.out.println("Meow"); }
}

Animal animal = new Dog();
animal.speak(); // Bark
```

The caller works with the `Animal` contract; the actual object's implementation determines the behaviour.

## 2.5 Abstraction vs. encapsulation — high-frequency comparison

| Point | Abstraction | Encapsulation |
|---|---|---|
| Main question | What should the caller see? | How is state bundled and protected? |
| Focus | Contract and essential behaviour | State integrity and controlled access |
| Hides / protects | Unnecessary implementation complexity | Internal state and representation |
| Common Java mechanisms | Interfaces, abstract classes, APIs | Classes, access control, methods |
| Example | Call `pay()` without knowing payment internals | Prevent invalid balance updates |

**Memory hook:** Abstraction hides unnecessary complexity; encapsulation protects an object's internal state. They complement each other; they are not the same.

**Can one exist without the other?** They are related but not identical. A type can expose a simple API without strongly protecting all its state; a class can make fields private but still expose a complicated, low-level API. Good designs commonly use both.

## 2.6 Levels of data abstraction

There is no single universal list used by every OOP language or interview. Broadly, abstraction can be viewed in layers: a **conceptual** view of what a component does, a **logical/design** view of its responsibilities and relationships, and a lower-level **implementation** view of how it works. Each caller should see only the detail it needs.

---

# 3. Inheritance and object relationships

## 3.1 Inheritance terminology

- **Superclass / base class / parent class:** the class being inherited from.
- **Subclass / derived class / child class:** the class that inherits.

A subclass can use accessible inherited members, add members of its own, and specialise overridable methods.

## 3.2 Types of inheritance

| Type | Meaning | Example shape |
|---|---|---|
| **Single** | One subclass derives from one base class | `Dog extends Animal` |
| **Multilevel** | A class derives from a class that itself derives from another class | `Puppy → Dog → Animal` |
| **Hierarchical** | Multiple subclasses derive from one base class | `Dog` and `Cat` extend `Animal` |
| **Multiple** | One class derives from more than one base class | One child, multiple parents |
| **Hybrid** | A combination of inheritance patterns | Combination of the above |
| **Multipath** | A derived class reaches a common ancestor through multiple paths | Can lead to the diamond problem |

**Language note:** Java classes support single class inheritance (and therefore can form multilevel and hierarchical structures). A Java class can implement multiple interfaces. C++ and Python support multiple class inheritance; their detailed rules differ.

## 3.3 Multiple inheritance and the diamond problem

**Multiple inheritance** means one class inherits from more than one parent class. It can combine capabilities, but can create ambiguity if parent classes provide members with the same name or share a common ancestor.

The **diamond problem** occurs when `B` and `C` both inherit from `A`, and `D` inherits from both `B` and `C`. `D` may have two paths to the shared ancestor, raising questions about which implementation or base-class subobject should be used.

- **C++:** supports multiple class inheritance. Virtual inheritance can ensure that a most-derived object contains one shared virtual base subobject. Name or method ambiguity may still need explicit resolution.
- **Java:** avoids this class-inheritance problem by disallowing multiple class inheritance. If unrelated interfaces provide conflicting default methods, the implementing class must resolve the conflict by overriding the method; `InterfaceName.super.method()` can be used where permitted.

## 3.4 Limitations of inheritance

- **Tight coupling:** subclasses depend on superclass design and behaviour.
- **Rigid hierarchies:** later changes to the hierarchy can be difficult.
- **Complexity:** deep or broad hierarchies are harder to understand and test.
- **Fragile base class risk:** a parent change can unintentionally affect subclasses.
- **Misuse for reuse:** inheritance is a poor fit when the relationship is not truly “is-a.”

**Design habit:** Prefer composition for a “has-a” relationship and use inheritance for a genuine, substitutable “is-a” relationship.

## 3.5 Association vs. aggregation vs. composition

All three describe relationships between objects. Aggregation and composition are commonly treated as specialised forms of association. The key distinction is **ownership and lifecycle**, not merely whether one object holds a reference to another.

| Relationship | Meaning | Ownership / lifecycle | Example |
|---|---|---|---|
| **Association** | Objects know about or use each other | No ownership implied | A teacher uses a whiteboard |
| **Aggregation** | Weak whole–part relationship | Part can exist independently of the whole | A department has teachers |
| **Composition** | Strong whole–part relationship | Whole owns/manages the part's lifecycle conceptually | An order owns its order lines |

**UML notation:** Association = ordinary line; aggregation = hollow diamond at the whole end; composition = filled diamond at the whole end.

**Nuance:** “The child always dies when the parent dies” is a simplified teaching rule, not a universal runtime law. Composition expresses strong ownership/lifecycle responsibility in the model. Whether a component should be modelled as composition depends on the design's ownership and lifecycle semantics.

**Memory hook:** Association = related; aggregation = weak has-a; composition = strong ownership.

## 3.6 Composition over inheritance

“Composition over inheritance” means preferring to build behaviour by holding and collaborating with other objects (**has-a**) rather than creating deep inheritance hierarchies (**is-a**).

Inheritance can tightly couple a subclass to its parent's design. Composition lets a class delegate work to a collaborator, and that collaborator can often be replaced or configured independently — sometimes at runtime.

**Example:** Instead of creating a long hierarchy of user types for every membership tier, a `User` can hold a `MembershipPolicy` or strategy object that supplies the relevant behaviour.

**Do not overcorrect:** Inheritance is still appropriate when the subtype genuinely satisfies the base type's behavioural contract.

---

# 4. Polymorphism and method dispatch

## 4.1 Method overloading — compile-time selection

**Definition:** Method overloading means defining multiple methods with the same name but different parameter lists (different number, types, or order of parameters). The compiler selects the applicable overload using the call's argument types and language rules.

```java
class Printer {
    void print(int value) {
        System.out.println(value);
    }

    void print(String value) {
        System.out.println(value);
    }
}

Printer printer = new Printer();
printer.print(10);       // int overload
printer.print("hello"); // String overload
```

- Inheritance is not required; overloading commonly occurs in the same class but can also involve inherited methods.
- In Java, changing only the return type does **not** create a valid overload.

## 4.2 Method overriding — runtime dispatch

**Definition:** Method overriding occurs when a subclass provides a new implementation of an inherited instance method with a compatible signature.

```java
class Animal {
    void speak() {
        System.out.println("...");
    }
}

class Dog extends Animal {
    @Override
    void speak() {
        System.out.println("Bark");
    }
}

Animal animal = new Dog();
animal.speak(); // Bark
```

The reference type is `Animal`, but the actual object is `Dog`, so the `Dog` implementation runs.

### Java overriding rules

- The inherited instance method must be overridable and the signature must match under Java's rules.
- The return type must be the same or covariant (a subtype reference return type). Primitive return types must match.
- Visibility cannot be reduced; it may be widened.
- An override cannot add broader checked exceptions than the parent method allows.
- `@Override` helps the compiler detect mistakes.
- `private` methods are not inherited as overridable methods; `static` methods are hidden rather than overridden; `final` methods cannot be overridden.

## 4.3 Overloading vs. overriding

| Point | Overloading | Overriding |
|---|---|---|
| Purpose | Same method name, different parameters | Subclass specialises inherited behaviour |
| Parameters | Must differ | Match under overriding rules |
| Inheritance | Not required | Requires a subtype relationship and an overridable inherited method |
| Selection | Compile time | Runtime for overridden instance-method dispatch |
| Example | `print(int)` / `print(String)` | `Dog.speak()` replaces `Animal.speak()` |

**Interview one-liner:** “Overloading is resolved at compile time from the method arguments; overriding is dispatched at runtime based on the actual object.”

## 4.4 Return type, visibility, and checked exceptions

- **Return type:** an overriding method may use a *covariant return type* — a more specific reference type. For example, a parent method can return `Animal` while the override returns `Dog`. Primitive return types must match.
- **Visibility:** the override may keep or widen access, but it cannot make the method less accessible. For example, `protected` can become `public`, but not `private`.
- **Parameters:** the method signature must remain compatible; changing the parameter list is overloading, not overriding.
- **Checked exceptions:** the override cannot add broader checked exceptions than the parent method allows. It may throw the same, narrower, or no checked exceptions. Unchecked exceptions are not restricted by this rule.

**Why?** Code using the parent type must remain valid when the actual object is a subclass.

## 4.5 Static vs. dynamic binding

**Binding** connects a method call to the implementation that will execute.

- **Static / early binding:** resolved at compile time. Typical examples include overloaded methods and static method calls.
- **Dynamic / late binding:** overridden instance methods are selected at runtime based on the actual object.

In common interview terminology, overloading is called compile-time polymorphism and overriding is called runtime polymorphism.

## 4.6 Dynamic dispatch and vtables

**Dynamic dispatch** is the runtime process of selecting the overridden instance method for the actual object.

A **virtual method table (vtable)** is a common implementation technique in languages/runtimes such as C++. Many JVM implementations use method tables or equivalent mechanisms, but the Java Virtual Machine specification does not require a literal vtable layout. Treat a vtable as a useful conceptual model, not a Java language guarantee.

Modern runtimes may optimise calls through techniques such as inlining or devirtualisation. Do not claim that every polymorphic call necessarily costs one extra pointer lookup; measure before optimising.

## 4.7 Can static, private, and final methods be overridden?

No, but for different reasons:

- **Static:** a subclass can declare a static method with the same signature, but this is **method hiding**, not overriding. Selection depends on the compile-time type/class context.
- **Private:** a private method is not inherited as an overridable member. A same-named method in a subclass is a separate method.
- **Final:** a final instance method is explicitly prohibited from being overridden.

## 4.8 Field hiding is not method overriding [Java]

Fields are not dynamically dispatched. Field access is resolved using the reference's compile-time type.

```java
class Parent {
    final int value = 5;
}

class Child extends Parent {
    final int value = 10;
}

Parent ref = new Child();
System.out.println(ref.value); // 5
```

**Why:** `value` is a field, so `ref.value` is resolved using the declared reference type `Parent`. By contrast, overridden instance methods use runtime dispatch.

## 4.9 Upcasting vs. downcasting [Java]

```java
Animal animal = new Dog(); // Upcasting: Dog viewed as Animal.

if (animal instanceof Dog) {
    Dog dog = (Dog) animal; // Checked downcast.
}
```

- **Upcasting:** subclass to superclass; safe and common.
- **Downcasting:** superclass reference to a subclass; valid only if the object really is that subtype. An invalid cast throws `ClassCastException`.
- Prefer polymorphic methods over repeated downcasts.

## 4.10 Operator overloading

Operator overloading lets a programmer define how an operator behaves for a user-defined type.

- **C++:** supported. For example, a `Complex` class may define `operator+`.
- **Java:** general user-defined operator overloading is not supported. The `+` operator has built-in behaviour for numeric addition and string concatenation.
- **C++ caveat:** some operators, including `.`, `.*`, `::`, and `?:`, cannot be overloaded.

---

# 5. Constructors and object lifecycle

## 5.1 What is a constructor?

A constructor initialises a newly created object. It establishes initial state and may validate values supplied during creation.

**Java rules:**

- Has the same name as the class.
- Has no return type — not even `void`.
- Can be overloaded.
- Is not inherited and cannot be overridden.

## 5.2 Constructor overloading and chaining

Constructor overloading means defining multiple constructors with different parameter lists so an object can be initialised in different ways.

```java
class User {
    private final String name;
    private final int age;

    User() {
        this("Guest");
    }

    User(String name) {
        this(name, 0);
    }

    User(String name, int age) {
        this.name = name;
        this.age = age;
    }
}
```

**Constructor chaining** reuses initialisation logic:

- `this(...)` calls another constructor in the same class.
- `super(...)` calls a superclass constructor.

A constructor cannot invoke both directly; a `this(...)` chain eventually reaches a constructor that invokes the superclass constructor.

> **Java version note:** Older interview explanations say `this(...)` or `super(...)` must be the first statement. Java 25 introduced *flexible constructor bodies*, allowing a restricted constructor prologue before an explicit constructor invocation. The key construction-order rules remain. For code targeting older Java releases, use the traditional first-statement rule. See [Oracle Java 25 — Flexible Constructor Bodies](https://docs.oracle.com/en/java/javase/25/language/flexible-constructor-bodies.html).

## 5.3 Default vs. no-argument constructor [Java]

- If a class declares **no constructor**, Java supplies a compiler-generated default no-argument constructor.
- If you declare any constructor, Java does **not** automatically add that default constructor.
- A programmer-written no-argument constructor is a no-argument constructor, but it is not the compiler-provided default constructor.

## 5.4 Other constructor terms — language-specific

| Term | Meaning / language note |
|---|---|
| Parameterized constructor | Accepts arguments to initialise object state. |
| Copy constructor | C++ constructor that initialises an object from another object of the same class. Java has no built-in copy-constructor mechanism, but a class can define one manually. |
| Private constructor | Restricts construction from outside the class; useful for controlled creation, factories, or some Singleton designs. |
| Static constructor | Supported in C# for one-time type initialisation. Java uses static field initialisers/static initialisation blocks instead. |

## 5.5 `this` vs. `super` [Java]

- `this` refers to the current object.
- `this(...)` calls another constructor in the same class.
- `super` refers to the superclass portion of the current object.
- `super(...)` calls a superclass constructor.
- `super.method()` invokes the superclass implementation where accessible.

If a constructor does not explicitly invoke another constructor, Java normally inserts a no-argument `super()` call. If the parent has no accessible no-argument constructor, the child must explicitly call an appropriate `super(arguments...)` constructor; otherwise compilation fails.

## 5.6 Destructor and cleanup

- **C++:** supports destructors (`~ClassName()`), which run when an object's lifetime ends. Modern C++ commonly uses RAII and resource-managing types so cleanup is tied to object lifetime.
- **Java:** has garbage collection, not deterministic C++-style destructors. Do not rely on garbage collection to close files, sockets, or database connections.
- Use `try`-with-resources for `AutoCloseable` resources, or explicitly call `close()` when appropriate.
- Java `finalize()` is deprecated for removal and should not be used for cleanup; its timing was unpredictable.

## 5.7 Can you overload `main()`? [Java]

Yes. You can declare multiple methods named `main` with different parameter lists. The Java launcher starts from a recognised entry-point signature; overloaded methods are ordinary methods unless explicitly called.

---

# 6. Classes, interfaces, and Java modifiers

## 6.1 Abstract class vs. interface [Java]

Both support abstraction and define types that other classes can extend or implement. Neither can be instantiated directly.

| Feature | Abstract class | Interface |
|---|---|---|
| Declaration | `abstract class` | `interface` |
| Constructors | Yes | No |
| Ordinary per-object instance fields | Yes | No |
| Constants | Can have constants | Fields are implicitly `public static final` |
| Methods | Abstract and concrete methods | Abstract, `default`, `static`, and private helper methods in modern Java |
| Inheritance | A class extends one class | A class can implement multiple interfaces |
| Typical purpose | Shared state and implementation for related classes | Capability/contract that different classes can implement |

**Choose an abstract class when** closely related classes need shared state, constructors, protected helpers, or common implementation.

**Choose an interface when** you want to define a capability/contract that potentially unrelated classes can implement, or allow a class to implement multiple contracts.

**Rule of thumb:** shared base state and implementation → abstract class; shared capability or contract → interface.

### Common follow-ups

- Can an abstract class be instantiated directly? **No.** A concrete subclass must implement its remaining abstract methods before its objects can be created.
- Can an abstract class reference point to an object? **Yes.** It can refer to a concrete subclass instance.
- Can an interface contain only abstract methods? **No.** Modern Java interfaces can also contain `default`, `static`, and private methods.
- Why use an abstract class if interfaces have default methods? Interfaces cannot have per-object instance fields or constructors. An abstract class remains useful when shared instance state, constructor logic, or a single base-class relationship is important.

**Java interface facts:**

- Interface fields are implicitly `public static final` constants.
- Interfaces can declare abstract, default, static, and private methods (private interface methods are available from Java 9).
- Interfaces do not have constructors or per-instance fields.
- A class can implement multiple interfaces.
- If unrelated interfaces provide conflicting default methods, the class must resolve the conflict by overriding the method.

## 6.2 `static` members and methods [Java]

Static members belong to the class rather than to an individual instance.

```java
class Counter {
    static int total = 0;

    Counter() {
        total++;
    }

    static int getTotal() {
        return total;
    }
}

new Counter();
new Counter();
System.out.println(Counter.getTotal()); // 2
```

- One class-level variable is shared by instances.
- A static method can be called using the class name; no object is needed for that call.
- A static method cannot directly access instance fields or call instance methods because there is no implicit `this`; it can access them through an explicit object reference.
- Static methods are hidden, not overridden. Selection depends on the compile-time type/reference.

**Can a base-class method be called without creating a base-class object?** It depends on the method. A static method can be called using the class name. An inherited instance method can be called on a subclass object. A subclass can call an accessible superclass implementation using `super.method()` from an instance context. An instance method still needs an object on which to operate.

## 6.3 `final` keyword [Java]

| Applied to | Meaning |
|---|---|
| Variable | Can be assigned only once. If it refers to an object, the reference cannot be reassigned, but the object's mutable state may still change. |
| Method | Cannot be overridden by subclasses. |
| Class | Cannot be subclassed. |

**Interview trap:** A `final` reference does not automatically make the referenced object immutable. A `final` object reference may still refer to a mutable object.

## 6.4 Java access modifiers

| Modifier | Same class | Same package | Subclass outside package | Unrelated class outside package |
|---|---:|---:|---:|---:|
| `public` | Yes | Yes | Yes | Yes |
| `protected` | Yes | Yes | Yes, subject to Java's subclass/reference access rules | No |
| package-private (no keyword) | Yes | Yes | No | No |
| `private` | Yes | No | No | No |

The cross-package `protected` rule has details involving the subclass and the reference used; avoid reducing it to “any derived class can access it from anywhere.”

**Cross-language note:** `internal` and `protected internal` are C# access modifiers, not Java modifiers. C++ has a different access model and `friend` access.

## 6.5 Types of variables in Java

**By declaration location:**

- **Local variable:** declared inside a method, constructor, or block. It must be definitely assigned before use; it does not receive the same automatic default initialisation as fields.
- **Instance variable:** a non-static field; each object has its own field value.
- **Static variable:** a class field shared by all instances of that class.

**By what they hold:**

- **Primitive variable:** stores a primitive value such as `int`, `double`, or `boolean`.
- **Reference variable:** stores a reference to an object (or `null`).

These are two different classifications. For example, an instance variable may be primitive or a reference.

---

# 7. Object semantics, copying, and immutability

## 7.1 `==` vs. `.equals()` [Java]

- For **primitive values**, `==` compares values.
- For **object references**, `==` checks whether both references point to the same object (identity).
- `.equals()` checks logical equality as defined by the class. The default implementation inherited from `Object` behaves like identity comparison; classes such as `String` override it to compare content.

Use `a.equals(b)` for string/content comparison when `a` is known to be non-null. Use `Objects.equals(a, b)` when either reference may be null.

## 7.2 `Object` methods: `equals()`, `hashCode()`, and `toString()`

Every Java class ultimately inherits from `Object`.

- `equals(Object)`: defines logical equality. The default implementation compares object identity.
- `hashCode()`: returns an integer used by hash-based collections.
- `toString()`: returns a string representation.

**Contract:** If two objects are equal according to `equals()`, they must return the same `hashCode()`. The reverse is not required; hash collisions are possible.

If you override `equals()`, override `hashCode()` consistently too — especially when objects are used as `HashMap` keys or stored in `HashSet`.

## 7.3 Why do `HashMap` and `HashSet` need both methods?

1. `hashCode()` helps locate a bucket.
2. `equals()` distinguishes matching keys/elements within that bucket.
3. Equal objects must have equal hash codes.
4. A key's equality/hash-relevant state should not change while it is stored in a hash-based collection.

**Follow-up:** Can the same hash code prove two objects are equal? **No.** Different objects can have the same hash code; `equals()` determines logical equality.

## 7.4 Is Java pass-by-value or pass-by-reference?

**Interview answer:** Java is **always pass-by-value**.

- For a primitive, the copied value is the primitive value.
- For an object, the copied value is the reference to the object.

A method can mutate the object through its copied reference, so the caller can observe the changed object. But reassigning the parameter to point to a new object changes only the local copy of the reference; it does not reassign the caller's variable.

```java
class Dog {
    String name;
}

void rename(Dog dog) {
    dog.name = "Bruno"; // Caller sees the object's changed state.
}

void replace(Dog dog) {
    dog = new Dog(); // Caller’s reference is unchanged.
}
```

**Avoid saying:** “Java passes objects by reference.” The precise wording is: **Java passes the reference by value.**

## 7.5 Shallow copy vs. deep copy

- **Shallow copy:** creates a new outer object, but referenced nested objects are shared.
- **Deep copy:** also copies the relevant nested mutable objects, so the copy is independent to the intended depth.

```text
Shallow: copy ──┐
                ├──> same nested object
Original ───────┘

Deep:    copy ─────> copied nested object
Original ──────────> original nested object
```

In Java, `Object.clone()` performs a shallow field copy by default. A class generally needs to implement `Cloneable` for `super.clone()` to succeed; otherwise `CloneNotSupportedException` is thrown. A deep clone must explicitly copy the mutable fields and, where needed, the objects they reference.

Often, a **copy constructor** or dedicated copy/factory method is easier to understand and maintain than `clone()`.

**When is shallow copying safe?** When shared referenced objects are immutable or intentionally shared. Sharing a `String` is safe; sharing a mutable list can cause changes through one copy to appear in the other.

## 7.6 How do you design an immutable class? [Java]

A practical checklist:

1. Make the class `final` — a straightforward way to prevent subclasses from adding mutability.
2. Make fields `private` and `final`.
3. Initialise all required state in the constructor; do not provide setters.
4. Do not expose mutable internal objects. Make defensive copies on input and output.
5. Ensure the constructor does not let `this` escape before construction is complete.

For nested collections or objects, a shallow defensive copy may not be enough: copy mutable elements too, or store immutable representations. `String` is a familiar immutable type.

**Why are immutable objects useful in multithreaded code?** Once safely constructed and safely published, an object's state cannot change, so multiple threads can share it without coordinating mutations to that state. Immutability removes a major source of race conditions; it does not excuse unsafe construction or unsafe publication.

---

# 8. Exceptions, memory, and resource management

> These are frequent Java interview topics, but they are **not additional pillars of OOP**.

## 8.1 What is an exception?

An **exception** is an object representing an abnormal condition that interrupts the normal flow of a program. **Exception handling** is the process of responding to exceptional conditions so the program can fail safely, recover where appropriate, or report a useful error.

## 8.2 `Throwable` hierarchy [Java]

```text
Throwable
├── Error
└── Exception
    ├── Checked exceptions (except RuntimeException and its subclasses)
    └── RuntimeException
        └── Unchecked exceptions
```

- **Checked exceptions:** the compiler requires code to catch them or declare them with `throws`. Examples: `IOException`, `SQLException`.
- **Unchecked exceptions:** `RuntimeException` and its subclasses; the compiler does not require catch/declare. Examples: `NullPointerException`, `IllegalArgumentException`, `IndexOutOfBoundsException`.
- **Error:** serious JVM/environment problems, such as `OutOfMemoryError` or `StackOverflowError`. Applications generally should not try to handle most errors as ordinary business failures.

A useful design guideline: use checked exceptions when callers can reasonably be expected to handle or declare the condition; use unchecked exceptions for programming errors or conditions callers generally cannot usefully recover from. This is a guideline, not an absolute law.

## 8.3 `throw` vs. `throws`

| Keyword | Meaning | Example |
|---|---|---|
| `throw` | Actually throws an exception object | `throw new IllegalArgumentException("Invalid age");` |
| `throws` | Declares exceptions a method may propagate | `void read() throws IOException` |

**Memory hook:** `throw` fires; `throws` declares.

## 8.4 `try`, `catch`, and `finally`

- `try`: encloses code that may throw an exception.
- `catch`: handles a matching exception type.
- `finally`: normally runs as control leaves the `try`/`catch`, including when a return is pending.

`finally` is not absolutely guaranteed: abrupt JVM/process termination or machine failure can prevent it from running.

```java
try {
    readFile();
} catch (IOException e) {
    System.err.println("Could not read file");
} finally {
    System.out.println("Cleanup");
}
```

Prefer **try-with-resources** for resources implementing `AutoCloseable`:

```java
try (BufferedReader reader =
         new BufferedReader(new FileReader("input.txt"))) {
    System.out.println(reader.readLine());
}
```

The resource is closed automatically, including when an exception occurs.

## 8.5 Custom exceptions

Extend `Exception` for a checked custom exception, or `RuntimeException` for an unchecked one.

```java
class InsufficientBalanceException extends RuntimeException {
    InsufficientBalanceException(String message) {
        super(message);
    }
}

if (amount > balance) {
    throw new InsufficientBalanceException("Insufficient balance");
}
```

Use a domain-specific exception when it makes an error clearer to callers or supports meaningful handling. Avoid creating custom exception classes without a real benefit.

## 8.6 Garbage collection (GC)

Garbage collection is JVM-managed memory reclamation. The garbage collector identifies heap objects that are no longer reachable from the program's live references and reclaims their memory.

- Developers generally do not manually free Java objects.
- An object being unused is not enough; it must be unreachable to be eligible for collection.
- The exact time of collection is not guaranteed.
- GC manages memory, not every external resource. Close files, sockets, and database connections explicitly, preferably with try-with-resources.

**Does garbage collection prevent all memory/resource leaks?** No. Objects that remain reachable unintentionally can accumulate, and external resources still need explicit cleanup.

## 8.7 Java `finalize()`

`finalize()` was an old Java mechanism that could be invoked by the garbage collector before reclaiming an object. It is deprecated for removal and is unpredictable; do not use it for cleanup. Prefer try-with-resources, explicit `close()`, or other deterministic resource-management techniques.

---

# 9. Java collections

Collections are frequent Java interview topics. Know the underlying structure, typical use case, and complexity — not just the class names.

## 9.1 `ArrayList` vs. `LinkedList`

| Point | `ArrayList` | `LinkedList` |
|---|---|---|
| Backing structure | Resizable array | Doubly linked list |
| Indexed access | `O(1)` | `O(n)` |
| Append | Amortized `O(1)` | `O(1)` |
| Insert/remove in middle | `O(n)` due to shifting | `O(1)` once the target node/position is known; finding it is `O(n)` |
| Memory | Usually lower overhead | Higher overhead per element |
| Typical use | General-purpose list; reads/index access | Deque operations or node-based insertion/removal when the node is already known |

**Default choice:** `ArrayList` for most list use cases. `LinkedList` is not automatically faster for middle insertion because locating the position still takes time.

## 9.2 `HashMap` vs. `Hashtable` vs. `ConcurrentHashMap`

| Point | `HashMap` | `Hashtable` | `ConcurrentHashMap` |
|---|---|---|---|
| Thread safety | Not thread-safe | Synchronized methods | Designed for concurrent access |
| Null key/value | One null key; null values allowed | No null keys or values | No null keys or values |
| Typical status | Common general-purpose map | Legacy class | Common choice for concurrent map use cases |

Do not describe modern `ConcurrentHashMap` simply as using “segment-level locking.” Its implementation has changed over Java versions. The important interview point is its documented support for concurrent access; internal mechanics are not the API contract.

## 9.3 What backs common collections?

| Collection | Core implementation / property |
|---|---|
| `HashSet` | Uses a `HashMap` internally; elements are map keys |
| `LinkedHashMap` | Hash table plus linked ordering; normally insertion order |
| `LinkedHashSet` | Hash-based set that preserves insertion order |
| `TreeMap` | Red-black tree; keys sorted |
| `TreeSet` | Sorted set, backed by a `TreeMap` |

**Typical complexity** (average/expected case where applicable):

- `HashMap` / `HashSet`: expected `O(1)` basic operations with a good hash distribution.
- `TreeMap` / `TreeSet`: `O(log n)` basic operations.
- `LinkedHashMap` / `LinkedHashSet`: expected `O(1)` basic operations, with ordering overhead.

## 9.4 Collection selection — quick rule

- Need a general-purpose list: start with `ArrayList`.
- Need key/value lookup: consider `HashMap`.
- Need predictable insertion iteration order: consider `LinkedHashMap` or `LinkedHashSet`.
- Need sorted keys/elements: consider `TreeMap` or `TreeSet`.
- Need a concurrent map: consider `ConcurrentHashMap` and understand its null restrictions.

---

# 10. Strings

## 10.1 Why is `String` immutable? [Java]

Java `String` objects are immutable: once created, their contents cannot change. Operations such as `concat()` return a new string rather than modifying the original.

Why immutability is useful:

- **Safe sharing:** multiple parts of a program can share a string without worrying that another part will mutate it.
- **Hash-based collections:** a string's hash value remains stable, making it a reliable map key.
- **String pool:** identical string literals can reuse pooled instances safely.
- **Security and reliability:** immutable values reduce risks caused by unexpected mutation across API boundaries.

`String` is final, and its immutability is enforced by its implementation — not merely by the `final` keyword.

## 10.2 `StringBuilder` vs. `StringBuffer`

| Type | Mutable? | Thread safety |
|---|---|---|
| `StringBuilder` | Yes | Not synchronised |
| `StringBuffer` | Yes | Synchronised |

Use `StringBuilder` for repeated string construction in ordinary single-threaded code. Use `StringBuffer` only when its synchronised behaviour is specifically needed; synchronisation does not automatically make a multi-step operation logically atomic.

---

# 11. Design principles: cohesion, coupling, and SOLID

These are design principles, not additional pillars of OOP.

## 11.1 Coupling

**Coupling** is the degree of dependency between modules or classes.

- **Tight coupling:** components depend heavily on each other's concrete details. A change in one component is more likely to force changes elsewhere.
- **Loose coupling:** components depend on stable abstractions or small interfaces, making them easier to replace, test, and evolve.

Lower, deliberate coupling generally improves testability, maintainability, and independent change.

## 11.2 Cohesion

**Cohesion** describes how strongly the responsibilities inside a module or class belong together. **High cohesion** means a class has a focused, clear responsibility; it is generally easier to understand, test, and maintain.

**Memory hook:** Coupling is about dependencies **between** components; cohesion is about relatedness **within** a component. Aim for **high cohesion and low coupling**.

## 11.3 SOLID principles

| Letter | Principle | Interview-ready meaning |
|---|---|---|
| **S** | Single Responsibility Principle | A class/module should have one coherent responsibility and one main reason to change. |
| **O** | Open/Closed Principle | Be open to extension while avoiding unnecessary modification of stable existing code. |
| **L** | Liskov Substitution Principle | A subtype should be usable wherever its base type is expected without breaking correctness or behavioural expectations. |
| **I** | Interface Segregation Principle | Prefer small, focused interfaces over large interfaces clients do not fully use. |
| **D** | Dependency Inversion Principle | High-level policy should depend on abstractions, not directly on low-level details. |

**Example of an SRP violation:** A `ReportService` that both parses input files and sends emails has two unrelated reasons to change. Separate parsing from notification so each component has a focused responsibility.

## 11.4 Limitations and trade-offs of OOP

- Can add unnecessary abstraction for small or data-oriented tasks.
- Poorly designed class hierarchies can increase complexity and coupling.
- Object models require design effort and can take time to evolve.
- Excessive indirection can make control flow harder to follow.
- OOP is not a replacement for testing, good architecture, or clear requirements.

---

# 12. Design patterns

A **design pattern** is a reusable approach to a recurring design problem — not a ready-made implementation that must always be used.

| Pattern | Core idea | Example |
|---|---|---|
| **Singleton** | Restricts a class to one shared instance within a defined scope | Process-wide configuration object |
| **Factory** | Encapsulates object creation and chooses an implementation | Select a parser based on file format |
| **Observer** | Subscribers are notified when a subject or event source changes | Notify listeners when an order status changes |
| **Strategy** | Makes an algorithm or behaviour interchangeable | Switch shipping-cost or discount calculations |

## 12.1 Is Singleton always a good idea?

No. Singleton can introduce global mutable state, hidden dependencies, tighter coupling, and harder unit testing. Prefer dependency injection when a dependency should be replaceable or testable. Use Singleton only when one shared instance is genuinely required within the relevant scope.

**Thread-safe Java options:**

- **Enum singleton:** concise and robust, including built-in serialisation handling.
- **Initialisation-on-demand holder:** a static nested holder class whose instance is created when the holder is first used.

Java class initialisation is thread-safe, so these approaches avoid manually implementing double-checked locking in many ordinary cases. “One instance” is scoped to the relevant class loader; separate class loaders can load separate copies of a class.

## 12.2 Why composition over inheritance?

Composition delegates behaviour to collaborators that can often be replaced independently; inheritance is appropriate for genuine substitutable subtypes. See [Section 3.6](#36-composition-over-inheritance).

---

# 13. Cross-language notes

## 13.1 Java vs. C++

| Feature | Java | C++ |
|---|---|---|
| Multiple class inheritance | Not supported; multiple interfaces are supported | Supported |
| Runtime dispatch | Instance methods use dynamic dispatch unless restricted (e.g. `static`, `private`, `final`) | Base-class methods generally need `virtual` for runtime polymorphism |
| Memory management | Garbage collection for object memory | Manual management is possible; RAII and smart pointers are common |
| Destructor | No deterministic C++-style destructor | Supports destructors |
| Interface construct | `interface` keyword | Commonly modelled using abstract classes with pure virtual functions |
| Operator overloading | User-defined operator overloading is not supported | Supported |
| Pointers | Object references; no pointer arithmetic for ordinary references | Pointers and references |
| Multiple-inheritance ambiguity | Class multiple inheritance avoided; interface default conflicts must be resolved | Virtual inheritance can be used for shared virtual base classes |

**Nuance:** Java references are not the same as C++ references. A Java variable of a class type holds an object reference, and Java does not expose pointer arithmetic.

## 13.2 Virtual function and pure virtual function [C++]

- **Virtual function:** a base-class member function declared with `virtual` so that a call through a base pointer/reference can dispatch to the derived override at runtime.
- **Pure virtual function:** declared by assigning `= 0` in a C++ base class. A class with at least one pure virtual function is abstract and cannot be instantiated directly. A concrete derived class must implement the required pure virtual functions.

## 13.3 Friend function [C++]

A **friend function** is not a member of a class, but the class grants it access to its private and protected members by declaring it with the `friend` keyword. Use it selectively because it grants access outside the class's normal member interface.

## 13.4 Class vs. structure

This comparison is language-dependent; do not give one universal answer.

- **C:** a `struct` groups fields; it does not have C++-style member functions or inheritance.
- **C++:** `class` and `struct` can both have data, methods, constructors, and inheritance. The main default difference is access: `class` members and inheritance are private by default; `struct` members and inheritance are public by default.
- **C#:** both are user-defined types, but a `class` is a reference type and a `struct` is a value type, with other differences in inheritance and copying semantics.

## 13.5 C# abstract class example

```csharp
abstract class Shape
{
    public abstract double CalculateArea();
}

class Circle : Shape
{
    private readonly double radius;

    public Circle(double radius)
    {
        this.radius = radius;
    }

    public override double CalculateArea()
    {
        return Math.PI * radius * radius;
    }
}
```

`Shape` defines a contract through an abstract method. `Circle` supplies the implementation and can be instantiated.

---

# 14. Code and output drills

**Method:** read the prompt, predict the output or compile-time issue, write your answer, and only then open the solution.

## Drill 1 — Dynamic dispatch [Java]

**Predict the output.**

```java
class Animal {
    void sound() {
        System.out.println("Animal");
    }
}

class Dog extends Animal {
    @Override
    void sound() {
        System.out.println("Dog");
    }
}

Animal value = new Dog();
value.sound();
```

<details>
<summary>Show answer and reasoning</summary>

```text
Dog
```

Overridden instance methods use runtime dispatch based on the actual object (`Dog`), not merely the reference type (`Animal`).
</details>

## Drill 2 — Field hiding [Java]

**Predict the output.**

```java
class Arithmetic {
    final int value = 5;
}

class AdvancedArithmetic extends Arithmetic {
    final int value = 10;
}

Arithmetic ref = new AdvancedArithmetic();
System.out.println(ref.value);
```

<details>
<summary>Show answer and reasoning</summary>

```text
5
```

Fields are hidden, not dynamically overridden. Field access is resolved using the reference's compile-time type (`Arithmetic`).
</details>

## Drill 3 — Visibility and overriding [Java]

**Does this compile? Why or why not?**

```java
class Parent {
    public void display() { }
}

class Child extends Parent {
    private void display() { }
}
```

<details>
<summary>Show answer and reasoning</summary>

No. A subclass cannot override a `public` superclass method with a `private` method because that would reduce access.

**Related trap:** A `private` method in a parent is not inherited and therefore is not overridden by a same-signature method in a child. If a child method is annotated with `@Override` but no inherited method is available to override, compilation fails. Removing `@Override` makes it a separate method, not an override.
</details>

## Drill 4 — Singleton with double-checked locking [Java]

**Understand why `volatile` is present.**

```java
public final class Singleton {
    private static volatile Singleton instance;

    private Singleton() { }

    public static Singleton getInstance() {
        if (instance == null) {
            synchronized (Singleton.class) {
                if (instance == null) {
                    instance = new Singleton();
                }
            }
        }
        return instance;
    }
}
```

`volatile` is required for correct double-checked locking in Java. For many applications, an `enum` Singleton or the initialisation-on-demand holder idiom is simpler and safer. Use the pattern only when a single shared instance is genuinely required.

## Drill 5 — Stack using a linked list [Python]

A stack follows **LIFO**: last in, first out. This example inserts and removes at the head of a singly linked list.

```python
class Node:
    def __init__(self, data):
        self.data = data
        self.next = None

class Stack:
    def __init__(self):
        self.head = None

    def is_empty(self):
        return self.head is None

    def push(self, data):
        node = Node(data)
        node.next = self.head
        self.head = node

    def pop(self):
        if self.is_empty():
            raise IndexError("pop from empty stack")
        value = self.head.data
        self.head = self.head.next
        return value
```

Both `push` and `pop` take **`O(1)`** time because they operate at the head of the list.

---

# 15. Rapid-revision sheet

Use this section for a quick pass immediately before an interview. Aim to recall the meaning before reading the right-hand column.

## 15.1 Definitions in one line

| Topic | One-line answer |
|---|---|
| OOP | Organises software around objects combining state and behaviour. |
| Class | A type/blueprint defining object structure and behaviour. |
| Object | A runtime instance with identity, state, and behaviour. |
| Method | An operation associated with a class or object. |
| Encapsulation | Bundles state and behaviour; controls access to preserve invariants. |
| Abstraction | Exposes essential operations while hiding implementation detail. |
| Inheritance | Derives a more specialised type from a base type (“is-a”). |
| Polymorphism | Uses a common contract with different implementations. |
| Overloading | Same method name, different parameter lists; compile-time selection. |
| Overriding | Subclass redefines an inherited instance method; runtime dispatch. |
| Association | Objects are related or use one another. |
| Aggregation | Weak whole–part relationship. |
| Composition | Strong whole–part ownership relationship. |
| Dynamic dispatch | Runtime selection of an overridden method. |
| Coupling | Degree of dependency between components. |
| Cohesion | How focused a component's responsibilities are. |
| Constructor | Initialises a newly created object. |
| Interface | A contract/capability that a class implements. |
| Abstract class | A non-instantiable base class that can share state and implementation. |
| `static` | Member belongs to the class, not an individual instance. |
| `final` variable | Can be assigned once; a referenced object may still be mutable. |
| `==` | Compares primitive values or object-reference identity. |
| `.equals()` | Checks logical equality as implemented by the class. |
| GC | Reclaims memory for unreachable objects; timing is not deterministic. |

## 15.2 Comparisons to memorise

| Compare | Recall |
|---|---|
| Abstraction vs. encapsulation | Hide complexity vs. protect/control state |
| Overloading vs. overriding | Different parameters / compile time vs. inherited method / runtime dispatch |
| Abstract class vs. interface | Shared base state/implementation vs. contract/capability |
| Association vs. aggregation vs. composition | Related vs. weak ownership vs. strong ownership |
| Static vs. dynamic binding | Compile-time selection vs. runtime dispatch |
| Field hiding vs. method overriding | Compile-time field access vs. runtime method dispatch |
| `==` vs. `.equals()` | Primitive value/reference identity vs. logical equality |
| Shallow vs. deep copy | Shared nested references vs. copied nested objects |
| `ArrayList` vs. `LinkedList` | Resizable array vs. doubly linked list |
| `HashMap` vs. `ConcurrentHashMap` | Not thread-safe vs. designed for concurrent access; null handling differs |
| `StringBuilder` vs. `StringBuffer` | Mutable, unsynchronised vs. mutable, synchronised |
| `throw` vs. `throws` | Throw now vs. declare possible propagation |
| Checked vs. unchecked exception | Catch/declare requirement vs. no compiler catch/declare requirement |
| Java vs. C++ object cleanup | GC-managed memory vs. destructors/RAII-based lifetime management |

## 15.3 High-frequency Java rules

- A Java class can extend **one** class and implement **multiple** interfaces.
- Constructors are **not inherited** and cannot be overridden; they can be overloaded.
- Static methods are **hidden**, not overridden.
- `private` methods are not overridden; `final` methods cannot be overridden.
- An abstract class cannot be instantiated directly.
- Interface fields are implicitly `public static final` constants.
- Java is always **pass-by-value**, including when the value passed is an object reference.
- If `equals()` is overridden, `hashCode()` must be consistent with it.
- Garbage collection does not replace explicit cleanup of external resources.
- `LinkedList` insertion/removal is `O(1)` only after the target node/position is known; finding it can be `O(n)`.
- A `final` reference does not make its referenced object immutable.
- Static methods are selected using compile-time type/class context; overridden instance methods use runtime dispatch.

## 15.4 Common interview traps — correct the claim

| Incorrect / incomplete claim | Better answer |
|---|---|
| “Abstraction and encapsulation are the same.” | Abstraction exposes a useful contract; encapsulation bundles and protects state. |
| “Overloading is runtime polymorphism.” | Overloading is selected at compile time; overriding enables runtime dispatch. |
| “Java supports multiple inheritance.” | Java does not support multiple inheritance of classes; it supports multiple interfaces. |
| “Interfaces can have instance fields.” | Interface fields are implicitly `public static final` constants. |
| “An abstract class can be instantiated.” | No; a concrete subclass must implement its remaining abstract methods. |
| “Static methods are overridden.” | Static methods are hidden; selection is based on compile-time type. |
| “Java passes objects by reference.” | Java passes a copy of the object reference; everything is pass-by-value. |
| “Every `finally` block is guaranteed to run.” | It normally runs during control-flow exit, but abrupt process/JVM termination can prevent it. |
| “A `LinkedList` always inserts in the middle in `O(1)`.” | Only the link operation is `O(1)` once the node is found; locating it is `O(n)`. |
| “`ConcurrentHashMap` is just a segmented `Hashtable`.” | It is a separate concurrent implementation; internal mechanics vary by Java version. |
| “Composition always means a part cannot exist outside the whole in reality.” | It models strong ownership/lifecycle responsibility in the software design. |
| “Singleton is always good.” | It can create global state and hidden dependencies; use it only when justified. |
| “A shallow copy duplicates the entire object graph.” | It copies the outer object while sharing referenced objects. |
| “Equal hash codes mean objects are equal.” | Hash collisions are allowed; `equals()` determines logical equality. |
| “A `final` object reference makes the object immutable.” | `final` prevents reassignment of the reference; the referenced object may still be mutable. |
| “Every JVM uses a literal vtable for Java dispatch.” | A vtable is a common implementation model, not a Java specification requirement. |

## 15.5 If they ask X, reach for Y

| Interview prompt | Key point to say |
|---|---|
| What are the four pillars? | Encapsulation, abstraction, inheritance, polymorphism. |
| Abstraction vs. encapsulation? | Abstraction hides implementation complexity; encapsulation protects internal state. |
| Same method name with different arguments? | Overloading; compile-time resolution. |
| Child changes an inherited method? | Overriding; runtime dispatch for instance methods. |
| Shared code/state for related classes? | Consider an abstract class. |
| Capability across unrelated types? | Interface. |
| Why no multiple class inheritance in Java? | Avoids class-inheritance ambiguity such as the diamond problem; interfaces provide multiple contracts. |
| How is an overridden method selected? | Dynamic dispatch based on the actual object. |
| Why override `equals()` and `hashCode()` together? | Hash-based collections require equal objects to have equal hash codes. |
| Need repeated string construction? | `StringBuilder` in typical single-threaded code. |
| Need a concurrent map? | Consider `ConcurrentHashMap`; it disallows null keys and values. |
| How to close a file safely? | Try-with-resources. |
| What makes good design? | High cohesion, low coupling, and appropriate SOLID principles. |

---

# 16. Active-recall cards

**How to use:** answer the question aloud before expanding the card. For a stronger test, cover the answer or copy the prompts into a flashcard app. Answers are deliberately brief; use the relevant chapter when you need depth or code.

## P1 — Core OOP

<details><summary>1. What is OOP?</summary>
A paradigm that organises software around objects combining state and behaviour.
</details>

<details><summary>2. Class vs. object?</summary>
A class defines a type; an object is a runtime instance of that type.
</details>

<details><summary>3. What are state, behaviour, and identity?</summary>
State is the current data; behaviour is the operations; identity distinguishes one object from another.
</details>

<details><summary>4. Name the four pillars.</summary>
Encapsulation, abstraction, inheritance, and polymorphism.
</details>

<details><summary>5. What is encapsulation?</summary>
Bundling state with the operations that manage it and controlling access to preserve invariants.
</details>

<details><summary>6. What is abstraction?</summary>
Exposing an essential contract while hiding implementation complexity.
</details>

<details><summary>7. Abstraction vs. encapsulation?</summary>
Abstraction simplifies the outside view; encapsulation protects and controls the inside state.
</details>

<details><summary>8. What is inheritance?</summary>
Deriving a specialised type from a base type to reuse or specialise behaviour when the “is-a” relationship is valid.
</details>

<details><summary>9. What is polymorphism?</summary>
Using a common type or contract while different implementations supply the behaviour.
</details>

<details><summary>10. What is the diamond problem?</summary>
Ambiguity in a multiple-inheritance hierarchy when a class reaches the same base member or state through multiple paths.
</details>

<details><summary>11. Association vs. aggregation vs. composition?</summary>
General relationship; weak whole–part where the part can exist independently; strong whole–part ownership where the whole controls the part's lifecycle in the model.
</details>

<details><summary>12. What does composition over inheritance mean?</summary>
Prefer collaborating with replaceable objects for “has-a” relationships; use inheritance for genuine substitutable “is-a” relationships.
</details>

## P1 — Polymorphism and dispatch

<details><summary>13. What is method overloading?</summary>
Same method name with different parameter lists; Java selects the applicable overload at compile time.
</details>

<details><summary>14. Can methods be overloaded by return type alone in Java?</summary>
No. The parameter list must differ.
</details>

<details><summary>15. What is method overriding?</summary>
A subclass provides a compatible implementation of an inherited instance method; runtime dispatch selects it for the actual object.
</details>

<details><summary>16. Overloading vs. overriding?</summary>
Overloading changes the parameter list and is selected at compile time; overriding specialises an inherited method and uses runtime dispatch.
</details>

<details><summary>17. What is a covariant return type?</summary>
An overriding method returns a more specific reference type than the parent method.
</details>

<details><summary>18. What happens to visibility and checked exceptions when overriding?</summary>
Visibility cannot be reduced; an override cannot add broader checked exceptions than the parent method allows.
</details>

<details><summary>19. Can static, private, or final methods be overridden?</summary>
No. Static methods are hidden; private methods are not inherited as overridable members; final methods explicitly prohibit overriding.
</details>

<details><summary>20. What is dynamic dispatch?</summary>
Runtime selection of the overridden instance method based on the actual object's class.
</details>

<details><summary>21. What is a vtable?</summary>
A common implementation structure used to help dispatch virtual methods; it is not mandated by the Java specification.
</details>

<details><summary>22. Field hiding vs. method overriding?</summary>
Field access is resolved using the compile-time reference type; overridden instance-method calls use runtime dispatch.
</details>

## P2 — Java language essentials

<details><summary>23. Abstract class vs. interface?</summary>
An abstract class can have constructors, instance state, and shared implementation. An interface defines a capability or contract and supports multiple implementation by a class.
</details>

<details><summary>24. Can an abstract class be instantiated directly?</summary>
No. It can be a reference type for an instance of a concrete subclass.
</details>

<details><summary>25. Can a Java interface have method bodies?</summary>
Yes. Modern interfaces can have default and static methods, plus private helper methods.
</details>

<details><summary>26. What is a default constructor?</summary>
The compiler-generated no-argument constructor supplied only when the class declares no constructor.
</details>

<details><summary>27. Are constructors inherited or overridden?</summary>
No. Constructors are not inherited and cannot be overridden; a child constructor can call a parent constructor with `super(...)`.
</details>

<details><summary>28. `this()` vs. `super()`?</summary>
`this(...)` calls another constructor in the same class; `super(...)` calls a superclass constructor.
</details>

<details><summary>29. What does `static` mean?</summary>
The member belongs to the class rather than to each individual instance.
</details>

<details><summary>30. What does `final` mean for a variable, method, and class?</summary>
A variable can be assigned once; a method cannot be overridden; a class cannot be subclassed. A final object reference may still refer to a mutable object.
</details>

<details><summary>31. What are Java's access levels?</summary>
`private`, package-private (no modifier), `protected`, and `public`.
</details>

<details><summary>32. Is Java pass-by-value or pass-by-reference?</summary>
Always pass-by-value. For an object argument, the copied value is the reference.
</details>

<details><summary>33. `==` vs. `.equals()`?</summary>
For primitives, `==` compares values; for object references, it compares identity. `.equals()` checks logical equality as implemented by the class.
</details>

<details><summary>34. Why override `equals()` and `hashCode()` together?</summary>
Equal objects must have equal hash codes so hash-based collections can find keys/elements consistently. The reverse is not required because collisions are possible.
</details>

<details><summary>35. Shallow copy vs. deep copy?</summary>
A shallow copy shares nested referenced objects; a deep copy duplicates the relevant nested mutable objects.
</details>

<details><summary>36. How do you design an immutable class?</summary>
Use private final fields, initialise them fully, avoid setters, prevent exposing mutable internals with defensive copies, and do not let `this` escape during construction.
</details>

## P2 — Java runtime and APIs

<details><summary>37. Checked vs. unchecked exceptions?</summary>
Checked exceptions must be caught or declared; unchecked exceptions (`RuntimeException` and subclasses) do not have that compiler requirement.
</details>

<details><summary>38. `throw` vs. `throws`?</summary>
`throw` actually throws an exception object; `throws` declares what a method may propagate.
</details>

<details><summary>39. Why use try-with-resources?</summary>
It automatically closes resources that implement `AutoCloseable`, including when an exception occurs.
</details>

<details><summary>40. Does garbage collection close files or sockets?</summary>
No. GC reclaims memory for unreachable objects; external resources need explicit cleanup.
</details>

<details><summary>41. `ArrayList` vs. `LinkedList`?</summary>
`ArrayList` is a resizable array with O(1) indexed access and is the usual default. `LinkedList` has O(n) indexed access; insertion/removal is O(1) only after the target node is known.
</details>

<details><summary>42. `HashMap` vs. `ConcurrentHashMap`?</summary>
`HashMap` is not thread-safe and allows a null key/value. `ConcurrentHashMap` supports concurrent access and allows neither null keys nor null values.
</details>

<details><summary>43. `StringBuilder` vs. `StringBuffer`?</summary>
Both are mutable. `StringBuilder` is unsynchronised; `StringBuffer` is synchronised.
</details>

## P3 — Design and cross-language follow-ups

<details><summary>44. What is coupling?</summary>
The degree of dependency between components. Aim for deliberate, low coupling.
</details>

<details><summary>45. What is cohesion?</summary>
How closely related the responsibilities within a component are. Aim for high cohesion.
</details>

<details><summary>46. Expand SOLID.</summary>
Single Responsibility, Open/Closed, Liskov Substitution, Interface Segregation, Dependency Inversion.
</details>

<details><summary>47. What is Singleton?</summary>
A pattern intended to provide one shared instance within a defined scope. It can introduce global state and hidden dependencies, so use it selectively.
</details>

<details><summary>48. What is Factory?</summary>
A pattern that encapsulates object-creation decisions so callers do not need to select concrete classes directly.
</details>

<details><summary>49. What is Observer?</summary>
A pattern where subscribers/listeners are notified when a subject or event source changes.
</details>

<details><summary>50. What is Strategy?</summary>
A pattern that makes an algorithm or behaviour interchangeable behind a common contract.
</details>

<details><summary>51. How does Java differ from C++ in inheritance and cleanup?</summary>
Java classes have single class inheritance and garbage-collected object memory; C++ supports multiple class inheritance and destructors/RAII-based lifetime management.
</details>

---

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
| **Before interview** | Read Section 15 only, then explain the four pillars and key comparisons aloud. |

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
