# Object-Oriented Programming (OOP) — Interview Guide

> **Audience:** Software engineers and developers  
> **Primary language:** Java  
> **Cross-language notes:** C++, C#, and Python are labelled where relevant.  
> **Goal:** Learn concepts, explain them clearly in interviews, and revise quickly.

## Contents

- [How to use this guide](#how-to-use-this-guide)
- [Part I — Core OOP](#part-i--core-oop)
  - [1. OOP fundamentals](#1-oop-fundamentals)
  - [2. The four pillars](#2-the-four-pillars-of-oop)
  - [3. Inheritance and object relationships](#3-inheritance-and-object-relationships)
  - [4. Polymorphism, overloading, overriding, and binding](#4-polymorphism-overloading-overriding-and-binding)
  - [5. Constructors and object lifecycle](#5-classes-constructors-and-object-lifecycle)
- [Part II — Java interview essentials](#part-ii--java-interview-essentials)
  - [6. Abstract classes, interfaces, modifiers, and members](#6-abstract-classes-interfaces-modifiers-and-members)
  - [7. Exceptions, memory management, and resources](#7-exceptions-memory-management-and-resources-java)
  - [8. Java collections](#8-java-collections-essentials)
  - [9. Strings and immutability](#9-strings-and-immutability-java)
- [Part III — Design and language-specific follow-ups](#part-iii--design-and-language-specific-follow-ups)
  - [10. Cohesion, coupling, and SOLID](#10-good-software-design-cohesion-coupling-and-solid)
  - [11. Design patterns](#11-common-design-patterns-to-recognize)
  - [12. Cross-language OOP notes](#12-cross-language-oop-notes)
- [Part IV — Code and output practice](#part-iv--code-and-output-practice)
  - [13. Common interview code questions](#13-common-interview-code-questions)
- [Part V — Interview revision system](#part-v--interview-revision-system)
  - [14. Rapid-revision sheet](#14-rapid-revision-sheet)
  - [15. Self-test and study plan](#15-self-test-and-study-plan)

---

## How to use this guide

This is a **single source of truth**, not a chronological question dump. Topics are grouped by concept, repeated questions are merged, and language-specific details are labelled.

| Priority | Sections | How deeply to learn |
|---|---|---|
| **P1 — Core** | 1–5 | Explain confidently, with an example and a common distinction. |
| **P2 — Java interview essentials** | 6–9 | Know the rules, edge cases, and small code examples. |
| **P3 — Design and deeper follow-ups** | 10–12 | Understand trade-offs and be ready to discuss design choices. |
| **Revision** | 13–15 | Use for active recall, mock interviews, and last-minute review. |

### The 4-step interview answer

For most conceptual questions, answer in this order:

1. **Define it** in one precise sentence.
2. **Explain why it matters** or what problem it solves.
3. **Give a small example** from code or software design.
4. **Add one distinction or caveat** to show depth.

Aim for a clear 20–40 second answer first. Expand only when the interviewer asks a follow-up.

### Recommended revision loop

- **Learn:** Read a section and understand the example.
- **Recall:** Hide the answer and explain the concept aloud.
- **Apply:** Write or predict a small code example.
- **Review:** Revisit weak topics the next day, then after a few days.

---

# Part I — Core OOP

## 1. OOP fundamentals

### 1.1 What is OOP?

**Interview answer:** Object-Oriented Programming (OOP) is a programming paradigm that structures software around **objects** that combine **state** (data) and **behaviour** (operations/methods). Classes define the structure and behaviour; objects are runtime instances of those classes.

OOP models software as collaborating objects. It can help organize systems with meaningful state, responsibilities, and relationships. It does **not** mean every program must represent a real-world object.

**Example:** A `BankAccount` object has state such as `balance` and behaviour such as `deposit()` and `withdraw()`.

> **Terminology:** “OOPS” is often used informally, but the standard name of the paradigm is **Object-Oriented Programming (OOP)**.

### 1.2 Class vs. object

- **Class:** A type or blueprint that defines the fields and methods its objects can have.
- **Object:** A particular runtime instance of a class, with its own identity and state.

| Class | Object |
|---|---|
| Defines structure and behaviour | Has actual state and uses the defined behaviour |
| Type / blueprint | Runtime instance |
| Example: `Car` | Example: `myCar`, a particular car object |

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

An object has three useful characteristics:

- **State:** its current field/property values.
- **Behaviour:** the operations it can perform.
- **Identity:** what distinguishes it from other objects, even if their field values are equal.

### 1.3 What is a method?

A **method** is a function associated with a class or object. It defines an operation or behaviour. A class groups related data and methods; a method performs a particular task.

### 1.4 Why use OOP?

- **Modularity:** split a system into objects/classes with clear responsibilities.
- **Encapsulation:** protect invariants and control access to state.
- **Reuse:** reuse behaviour through composition, interfaces, and inheritance.
- **Extensibility:** add implementations behind stable abstractions.
- **Maintainability and testability:** isolate responsibilities and dependencies.
- **Polymorphism:** work with different implementations through a common contract.

**Important caveat:** OOP does not automatically make code secure, reusable, or easy to maintain. Poor class boundaries, deep inheritance, unnecessary abstractions, and excessive indirection can make software harder to change.

### 1.5 Procedural programming vs. OOP

| Procedural approach | Object-oriented approach |
|---|---|
| Organizes a program mainly around procedures/functions | Organizes a program around objects and their collaborations |
| Data is often passed between functions or stored separately | Related data and behaviour can be grouped in objects |
| Reuse commonly comes from functions and modules | Reuse can come from functions, composition, interfaces, and inheritance |
| Often fits straightforward workflows and data transformations | Often fits domains with meaningful stateful entities and relationships |

**Interview nuance:** Neither paradigm is universally better. Procedural code can be modular and reusable; OOP can be over-engineered. Choose the design that best fits the problem.

### 1.6 What are the basic features of OOP?

The four commonly taught pillars are:

1. Encapsulation
2. Abstraction
3. Inheritance
4. Polymorphism

Classes, objects, fields, methods, message passing/method calls, and object relationships are supporting building blocks.

### 1.7 Who is the father of OOP?

**Alan Kay** is commonly credited with coining the term “object-oriented” and is often called the father of OOP. The history is broader: Simula, Smalltalk, and the work of several researchers contributed to the paradigm.

**Which languages support OOP?** Java, C++, C#, Python, Ruby, JavaScript, Scala, and PHP support object-oriented features. Many are multi-paradigm languages, so they also support procedural or functional styles. Simula is commonly cited as an early object-oriented language.

---

## 2. The four pillars of OOP

### 2.1 Encapsulation — bundle state and control access

**Interview answer:** Encapsulation groups data and the methods that operate on it, while controlling how callers access or modify the object's internal state.

**Why it matters:** It protects invariants, reduces accidental misuse, and lets the implementation change without changing the public API.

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

### 2.2 Abstraction — expose essentials, hide implementation

**Interview answer:** Abstraction exposes the essential operations of a component while hiding implementation details that callers do not need to know.

**Why it matters:** Callers depend on a clear contract rather than on implementation details, making implementations easier to replace.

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

A caller invokes `pay()` without knowing the payment processor's internal workflow. Common Java mechanisms include **interfaces**, **abstract classes**, and public APIs that expose only necessary operations.

### 2.3 Inheritance — derive an “is-a” type

**Interview answer:** Inheritance lets a subclass derive accessible state and behaviour from a superclass, then specialize or extend it.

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

A `Dog` is an `Animal`, so it can use the behaviour defined by `Animal`.

Use inheritance when the subtype genuinely satisfies the parent's contract. Prefer composition when the relationship is “has-a” or inheritance would create tight coupling.

### 2.4 Polymorphism — one contract, different behaviour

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

### 2.5 Abstraction vs. encapsulation — high-frequency question

| Point | Abstraction | Encapsulation |
|---|---|---|
| Main question | What should the caller see? | How is state bundled and protected? |
| Focus | Contract and essential behaviour | State integrity and controlled access |
| Hides/protects | Unnecessary implementation complexity | Internal state/representation |
| Common Java mechanisms | Interfaces, abstract classes, APIs | Classes, access control, methods |
| Example | Call `pay()` without knowing payment internals | Prevent invalid balance updates |

**Memory hook:** Abstraction hides unnecessary complexity; encapsulation protects an object's internal state. They complement each other; they are not the same.

### 2.6 What are the levels of data abstraction?

There is no single universal list used by every OOP language or interview. Broadly, abstraction can be viewed in layers: a **conceptual** view of what a component does, a **logical/design** view of its responsibilities and relationships, and a lower-level **implementation** view of how it works. Each caller should see only the detail it needs.

---

## 3. Inheritance and object relationships

### 3.1 Inheritance terminology

- **Superclass / base class / parent class:** the class being inherited from.
- **Subclass / derived class / child class:** the class that inherits.

A subclass can use accessible inherited members, add members of its own, and specialize overridable methods.

### 3.2 Types of inheritance

| Type | Meaning | Example shape |
|---|---|---|
| Single | One subclass derives from one base class | `Dog extends Animal` |
| Multilevel | A class derives from a class that itself derives from another class | `Puppy → Dog → Animal` |
| Hierarchical | Multiple subclasses derive from one base class | `Dog` and `Cat` extend `Animal` |
| Multiple | One class derives from more than one base class | One child, multiple parents |
| Hybrid | A combination of inheritance patterns | Combination of the above |
| Multipath | A derived class reaches a common ancestor through multiple paths | Can lead to the diamond problem |

**Language note:** Java classes support single class inheritance (and therefore can form multilevel and hierarchical structures). A Java class can implement multiple interfaces. C++ and Python support multiple class inheritance; their detailed rules differ.

### 3.3 Multiple inheritance and the diamond problem

**Multiple inheritance** means one class inherits from more than one parent class. It can combine capabilities, but can create ambiguity if parent classes provide members with the same name or share a common ancestor.

The **diamond problem** occurs when `B` and `C` both inherit from `A`, and `D` inherits from both `B` and `C`. `D` may have two paths to the shared ancestor, raising questions about which implementation or base-class subobject should be used.

- **C++:** supports multiple class inheritance. Virtual inheritance can ensure that a most-derived object contains one shared virtual base subobject.
- **Java:** avoids this class-inheritance problem by disallowing multiple class inheritance. If unrelated interfaces provide conflicting default methods, the implementing class must resolve the conflict by overriding the method; `InterfaceName.super.method()` can be used where permitted.

### 3.4 Limitations of inheritance

- **Tight coupling:** subclasses depend on superclass design and behaviour.
- **Rigid hierarchies:** later changes to the hierarchy can be difficult.
- **Complexity:** deep or broad hierarchies are harder to understand and test.
- **Fragile base class risk:** a parent change can unintentionally affect subclasses.
- **Misuse for code reuse:** inheritance is a poor fit when the relationship is not truly “is-a.”

**Design habit:** Prefer composition for a “has-a” relationship and use inheritance for a genuine, substitutable “is-a” relationship.

### 3.5 Association vs. aggregation vs. composition

All three describe relationships between objects. Aggregation and composition are commonly treated as specialized forms of association.

| Relationship | Meaning | Ownership / lifecycle | Example |
|---|---|---|---|
| Association | Objects know about or use each other | No ownership implied | A teacher uses a whiteboard |
| Aggregation | Weak whole–part relationship | Part can exist independently of the whole | A department has teachers |
| Composition | Strong whole–part relationship | Whole owns/manages the part's lifecycle conceptually | A house has rooms |

**UML notation:** Association = ordinary line; aggregation = hollow diamond at the whole end; composition = filled diamond at the whole end.

**Nuance:** “The child always dies when the parent dies” is a simplified teaching rule, not a universal runtime law. Composition expresses strong ownership/lifecycle responsibility in the model. Whether a component should be modelled as composition depends on the software design's ownership and lifecycle semantics.

**Memory hook:** Association = related; aggregation = weak has-a; composition = strong ownership.

---

## 4. Polymorphism, overloading, overriding, and binding

### 4.1 Method overloading — compile-time selection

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

### 4.2 Method overriding — runtime dispatch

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

**Java overriding rules to remember:**

- The inherited instance method must be overridable and the signature must match under Java's rules.
- The return type must be the same or covariant (a subtype reference return type).
- Visibility cannot be reduced.
- `@Override` helps the compiler detect mistakes.
- `private` methods are not inherited as overridable methods; `static` methods are hidden rather than overridden; `final` methods cannot be overridden.

### 4.3 Overloading vs. overriding

| Point | Overloading | Overriding |
|---|---|---|
| Purpose | Same method name, different parameters | Subclass specializes inherited behaviour |
| Parameters | Must differ | Match under overriding rules |
| Inheritance | Not required | Requires an inheritance/subtype relationship |
| Selection | Compile time | Runtime for overridden instance-method dispatch |
| Example | `print(int)` / `print(String)` | `Dog.speak()` replaces `Animal.speak()` |

**Interview one-liner:** “Overloading is resolved at compile time from the method arguments; overriding is dispatched at runtime based on the actual object.”

### 4.4 Static vs. dynamic polymorphism / binding

**Binding** connects a method call to the implementation that will execute.

- **Static / early binding:** resolved at compile time. Examples include overloaded methods and static method calls.
- **Dynamic / late binding:** overridden instance methods are selected at runtime based on the actual object.

In common interview terminology, overloading is called compile-time polymorphism and overriding is called runtime polymorphism.

### 4.5 Dynamic dispatch and vtables

**Dynamic dispatch** is the runtime process of selecting the overridden instance method for the actual object.

A **virtual method table (vtable)** is a common implementation technique in languages/runtimes such as C++. Many JVM implementations use method tables or equivalent mechanisms, but the Java Virtual Machine specification does not require a literal vtable layout. Explain the concept rather than claiming every object literally stores a vtable pointer.

### 4.6 Field hiding is not method overriding [Java]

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

### 4.7 Upcasting vs. downcasting [Java]

```java
Animal animal = new Dog(); // Upcasting: Dog viewed as Animal.

if (animal instanceof Dog) {
    Dog dog = (Dog) animal; // Checked downcast.
}
```

- **Upcasting:** subclass to superclass; safe and common.
- **Downcasting:** superclass reference to a subclass; valid only if the object really is that subtype. An invalid cast throws `ClassCastException`.
- Prefer polymorphic methods over repeated downcasts.

### 4.8 Operator overloading

Operator overloading lets a programmer define how an operator behaves for a user-defined type.

- **C++:** supported. For example, a `Complex` class may define `operator+`.
- **Java:** general user-defined operator overloading is not supported. The `+` operator has built-in behaviour for numeric addition and string concatenation.
- **C++ caveat:** some operators, including `.`, `.*`, `::`, and `?:`, cannot be overloaded.

---

## 5. Classes, constructors, and object lifecycle

### 5.1 What is a constructor?

A constructor initializes a newly created object. It establishes initial state and may validate values supplied during creation.

**Java rules:**

- Has the same name as the class.
- Has no return type—not even `void`.
- Can be overloaded.
- Is not inherited and cannot be overridden.

### 5.2 Constructor overloading and chaining

Constructor overloading means defining multiple constructors with different parameter lists so an object can be initialized in different ways.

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

**Constructor chaining** reuses initialization logic:

- `this(...)` calls another constructor in the same class.
- `super(...)` calls a superclass constructor.

In Java, a `this(...)` or `super(...)` constructor invocation must be the first statement in a constructor. A constructor cannot invoke both directly; chaining can pass through another constructor.

### 5.3 Default vs. no-argument constructor [Java]

- If a class declares **no constructor**, Java supplies a compiler-generated default no-argument constructor.
- If you declare any constructor, Java does **not** automatically add that default constructor.
- A programmer-written no-argument constructor is a no-argument constructor, but it is not the compiler-provided default constructor.

### 5.4 Other constructor terms — language-specific

| Term | Meaning / language note |
|---|---|
| Parameterized constructor | Accepts arguments to initialize object state. |
| Copy constructor | C++ constructor that initializes an object from another object of the same class. Java has no built-in copy-constructor mechanism, but a class can define one manually. |
| Private constructor | Restricts construction from outside the class; useful for controlled creation, factories, or some utility/Singleton designs. |
| Static constructor | Supported in C# for one-time type initialization. Java uses static field initializers/static initialization blocks instead. |

### 5.5 `this` vs. `super` [Java]

- `this` refers to the current object.
- `this(...)` calls another constructor in the same class.
- `super` refers to the superclass portion of the current object.
- `super(...)` calls a superclass constructor.
- `super.method()` invokes the superclass implementation where accessible.

### 5.6 Destructor and cleanup

- **C++:** supports destructors (`~ClassName()`), which run when an object's lifetime ends. Modern C++ commonly uses RAII and resource-managing types so cleanup is tied to object lifetime.
- **Java:** has garbage collection, not deterministic C++-style destructors. Do not rely on garbage collection to close files, sockets, or database connections.
- Use `try`-with-resources for `AutoCloseable` resources, or explicitly call `close()` when appropriate.
- Java `finalize()` is deprecated for removal and should not be used for cleanup; its timing was unpredictable.

---

# Part II — Java interview essentials

## 6. Abstract classes, interfaces, modifiers, and members

### 6.1 Abstract class vs. interface [Java]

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

**Choose an abstract class when** closely related classes need shared state, constructors, or common implementation.

**Choose an interface when** you want to define a capability/contract that potentially unrelated classes can implement, or allow a class to implement multiple contracts.

**Common follow-ups:**

- Can an abstract class be instantiated? **No.** A concrete subclass must implement its remaining abstract methods before its objects can be created.
- Can an abstract class reference point to an object? **Yes.** It can refer to a concrete subclass instance.
- Can an interface contain only abstract methods? **No.** Modern Java interfaces can also contain `default`, `static`, and private methods.

### 6.2 `static` members and methods [Java]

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

### 6.3 `final` keyword [Java]

| Applied to | Meaning |
|---|---|
| Variable | Can be assigned only once. If it refers to an object, the reference cannot be reassigned, but the object's mutable state may still change. |
| Method | Cannot be overridden by subclasses. |
| Class | Cannot be subclassed. |

**Interview trap:** A `final` reference does not automatically make the referenced object immutable. A `final` object reference may still refer to a mutable object.

### 6.4 Java access modifiers

| Modifier | Same class | Same package | Subclass outside package | Unrelated class outside package |
|---|---:|---:|---:|---:|
| `public` | Yes | Yes | Yes | Yes |
| `protected` | Yes | Yes | Yes, subject to Java's subclass/reference access rules | No |
| package-private (no keyword) | Yes | Yes | No | No |
| `private` | Yes | No | No | No |

The cross-package `protected` rule has details involving the subclass and the reference used; avoid reducing it to “any derived class can access it from anywhere.”

**Cross-language note:** `internal` and `protected internal` are C# access modifiers, not Java modifiers. C++ has a different access model and `friend` access.

### 6.5 Types of variables in Java

**By declaration location:**

- **Local variable:** declared inside a method, constructor, or block. It must be definitely assigned before use; it does not receive the same automatic default initialization as fields.
- **Instance variable:** a non-static field; each object has its own field value.
- **Static variable:** a class field shared by all instances of that class.

**By what they hold:**

- **Primitive variable:** stores a primitive value such as `int`, `double`, or `boolean`.
- **Reference variable:** stores a reference to an object (or `null`).

These are two different classifications. For example, an instance variable may be primitive or a reference.

### 6.6 `==` vs. `.equals()` [Java]

- For **primitive values**, `==` compares values.
- For **object references**, `==` checks whether both references point to the same object (identity).
- `.equals()` checks logical equality as defined by the class. The default implementation inherited from `Object` behaves like identity comparison; classes such as `String` override it to compare content.

Use `a.equals(b)` for string/content comparison when `a` is known to be non-null. Use `Objects.equals(a, b)` when either reference may be null.

### 6.7 `Object` methods: `equals()`, `hashCode()`, `toString()`

Every Java class ultimately inherits from `Object`.

- `equals(Object)`: defines logical equality. The default implementation compares object identity.
- `hashCode()`: returns an integer used by hash-based collections.
- `toString()`: returns a string representation.

**Contract:** If two objects are equal according to `equals()`, they must return the same `hashCode()`. The reverse is not required; hash collisions are possible.

If you override `equals()`, override `hashCode()` consistently too—especially when objects are used as `HashMap` keys or stored in `HashSet`.

### 6.8 Java is always pass-by-value

Java always passes a **copy of the argument**:

- For a primitive, the copied value is the primitive value.
- For an object, the copied value is the reference. A method can mutate the referenced object, but reassigning its local reference does not reassign the caller's variable.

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

**Interview trap:** Java is not pass-by-reference.

### 6.9 Shallow copy vs. deep copy

- **Shallow copy:** copies the outer object, but referenced nested objects are shared.
- **Deep copy:** also copies the relevant nested mutable objects, so the copy is independent to the intended depth.

```text
Shallow: copy ──┐
                ├──> same nested object
Original ───────┘

Deep:    copy ─────> copied nested object
Original ──────────> original nested object
```

The required copy depth depends on the object graph and whether referenced objects are mutable or intentionally shared.

---

## 7. Exceptions, memory management, and resources [Java]

### 7.1 What is an exception / exception handling?

An **exception** is an object representing an abnormal condition that interrupts the normal flow of a program. **Exception handling** is the process of responding to exceptional conditions so the program can fail safely, recover where appropriate, or report a useful error.

### 7.2 `Throwable` hierarchy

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

### 7.3 `throw` vs. `throws`

| Keyword | Meaning | Example |
|---|---|---|
| `throw` | Actually throws an exception object | `throw new IllegalArgumentException("Invalid age");` |
| `throws` | Declares exceptions a method may propagate | `void read() throws IOException` |

**Memory hook:** `throw` fires; `throws` declares.

### 7.4 `try`, `catch`, and `finally`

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

### 7.5 Custom exceptions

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

### 7.6 Garbage collection (GC)

Garbage collection is JVM-managed memory reclamation. The garbage collector identifies heap objects that are no longer reachable from the program's live references and reclaims their memory.

- Developers generally do not manually free Java objects.
- An object being unused is not enough; it must be unreachable to be eligible for collection.
- The exact time of collection is not guaranteed.
- GC manages memory, not every external resource. Close files, sockets, and database connections explicitly, preferably with try-with-resources.

**Does garbage collection prevent all memory/resource leaks?** No. Objects that remain reachable unintentionally can accumulate, and external resources still need explicit cleanup.

### 7.7 Java `finalize()`

`finalize()` was an old Java mechanism that could be invoked by the garbage collector before reclaiming an object. It is deprecated for removal and is unpredictable; do not use it for cleanup. Prefer try-with-resources, explicit `close()`, or other deterministic resource-management techniques.

---

## 8. Java collections essentials

Collections are frequent Java interview topics, although they are not OOP pillars.

### 8.1 `ArrayList` vs. `LinkedList`

| Point | `ArrayList` | `LinkedList` |
|---|---|---|
| Backing structure | Resizable array | Doubly linked list |
| Indexed access | `O(1)` | `O(n)` |
| Append | Amortized `O(1)` | `O(1)` |
| Insert/remove in middle | `O(n)` due to shifting | `O(1)` once the target node/position is known; finding it is `O(n)` |
| Memory | Usually lower overhead | Higher overhead per element |
| Typical use | General-purpose list; reads/index access | Deque operations or node-based insertion/removal when the node is already known |

**Default choice:** `ArrayList` for most list use cases. `LinkedList` is not automatically faster for middle insertion because locating the position still takes time.

### 8.2 `HashMap` vs. `Hashtable` vs. `ConcurrentHashMap`

| Point | `HashMap` | `Hashtable` | `ConcurrentHashMap` |
|---|---|---|---|
| Thread safety | Not thread-safe | Synchronized methods | Designed for concurrent access |
| Null key/value | One null key; null values allowed | No null keys or values | No null keys or values |
| Typical status | Common general-purpose map | Legacy class | Common choice for concurrent map use cases |

Do not describe modern `ConcurrentHashMap` simply as using “segment-level locking.” Its implementation has changed over Java versions. The important interview point is its documented support for concurrent access; its internal mechanics are not the API contract.

### 8.3 What backs common collections?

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

### 8.4 How do `HashMap` and `HashSet` use `hashCode()` and `equals()`?

1. `hashCode()` helps locate a bucket.
2. `equals()` distinguishes matching keys/elements within that bucket.
3. Equal objects must have equal hash codes.
4. A key's equality/hash-relevant state should not change while it is stored in a hash-based collection.

---

## 9. Strings and immutability [Java]

### 9.1 Why is `String` immutable?

Java `String` objects are immutable: once created, their contents cannot change. Operations such as `concat()` return a new string rather than modifying the original.

Why immutability is useful:

- **Safe sharing:** multiple parts of a program can share a string without worrying that another part will mutate it.
- **Hash-based collections:** a string's hash value remains stable, making it a reliable map key.
- **String pool:** identical string literals can reuse pooled instances safely.
- **Security and reliability:** immutable values reduce risks caused by unexpected mutation across API boundaries.

`String` is final, and its immutability is enforced by its implementation—not merely by the `final` keyword.

### 9.2 `StringBuilder` vs. `StringBuffer`

| Type | Mutable? | Thread safety |
|---|---|---|
| `StringBuilder` | Yes | Not synchronized |
| `StringBuffer` | Yes | Synchronized |

Use `StringBuilder` for repeated string construction in ordinary single-threaded code. Use `StringBuffer` only when its synchronized behaviour is specifically needed; synchronization does not automatically make a multi-step operation logically atomic.

---

# Part III — Design and language-specific follow-ups

## 10. Good software design: cohesion, coupling, and SOLID

These are design principles, not additional pillars of OOP.

### 10.1 Coupling

**Coupling** is the degree of dependency between modules or classes.

- **Tight coupling:** components depend heavily on each other's concrete details. A change in one component is more likely to force changes elsewhere.
- **Loose coupling:** components depend on stable abstractions or small interfaces, making them easier to replace, test, and evolve.

Lower, deliberate coupling generally improves testability, maintainability, and independent change.

### 10.2 Cohesion

**Cohesion** describes how strongly the responsibilities inside a module or class belong together. **High cohesion** means a class has a focused, clear responsibility; it is generally easier to understand, test, and maintain.

**Memory hook:** Coupling is about dependencies **between** components; cohesion is about relatedness **within** a component. Aim for **high cohesion and low coupling**.

### 10.3 SOLID principles

| Letter | Principle | Interview-ready meaning |
|---|---|---|
| S | Single Responsibility Principle | A class/module should have one coherent responsibility and one main reason to change. |
| O | Open/Closed Principle | Be open to extension while avoiding unnecessary modification of stable existing code. |
| L | Liskov Substitution Principle | A subtype should be usable wherever its base type is expected without breaking correctness or behavioural expectations. |
| I | Interface Segregation Principle | Prefer small, focused interfaces over large interfaces clients do not fully use. |
| D | Dependency Inversion Principle | High-level policy should depend on abstractions, not directly on low-level details. |

### 10.4 Trade-offs / limitations of OOP

- Can add unnecessary abstraction for small or data-oriented tasks.
- Poorly designed class hierarchies can increase complexity and coupling.
- Object models require design effort and can take time to evolve.
- Excessive indirection can make control flow harder to follow.
- OOP is not a replacement for testing, good architecture, or clear requirements.

---

## 11. Common design patterns to recognize

A design pattern is a reusable approach to a recurring design problem—not a ready-made implementation that must always be used.

| Pattern | Core idea | Example |
|---|---|---|
| Singleton | Restricts a class to one shared instance | Process-wide configuration object |
| Factory | Encapsulates object creation and chooses an implementation | Create a payment processor based on payment type |
| Observer | Subscribers are notified when a subject changes | UI event listeners |
| Strategy | Makes an algorithm/behaviour interchangeable | Swap pricing or sorting strategies |

**Singleton caution:** A global shared instance can introduce hidden dependencies and testing difficulties. Consider dependency injection or an ordinary scoped object before choosing Singleton. If using Singleton in Java, account for concurrency and safe initialization.

---

## 12. Cross-language OOP notes

### 12.1 Java vs. C++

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

### 12.2 Virtual function and pure virtual function [C++]

- **Virtual function:** A base-class member function declared with `virtual` so that a call through a base pointer/reference can dispatch to the derived override at runtime.
- **Pure virtual function:** Declared by assigning `= 0` in a C++ base class. A class with at least one pure virtual function is abstract and cannot be instantiated directly. A concrete derived class must implement the required pure virtual functions.

### 12.3 Friend function [C++]

A **friend function** is not a member of a class, but the class grants it access to its private and protected members by declaring it with the `friend` keyword. Use it selectively because it grants access outside the class's normal member interface.

### 12.4 Class vs. structure

This comparison is language-dependent; do not give one universal answer.

- **C:** A `struct` groups fields; it does not have C++-style member functions or inheritance.
- **C++:** `class` and `struct` can both have data, methods, constructors, and inheritance. The main default difference is access: `class` members and inheritance are private by default; `struct` members and inheritance are public by default.
- **C#:** Both are user-defined types, but a `class` is a reference type and a `struct` is a value type, with other differences in inheritance and copying semantics.

---

# Part IV — Code and output practice

## 13. Common interview code questions

### 13.1 Predict the output: dynamic dispatch [Java]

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

**Output:**

```text
Dog
```

**Why:** Overridden instance methods use runtime dispatch based on the actual object (`Dog`), not merely the reference type (`Animal`).

### 13.2 Predict the output: field hiding [Java]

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

**Output:**

```text
5
```

**Why:** Fields are hidden, not dynamically overridden. Field access is resolved using the reference's compile-time type (`Arithmetic`).

### 13.3 Visibility and overriding [Java]

A subclass cannot override a `public` superclass method with a `private` method because that would reduce access. This is a compile-time error:

```java
class Parent {
    public void display() { }
}

class Child extends Parent {
    private void display() { } // Compile-time error: weaker access.
}
```

**Related trap:** A `private` method in a parent is not inherited and therefore is not overridden by a same-signature method in a child. If a child method is annotated with `@Override` but no inherited method is available to override, compilation fails. Removing `@Override` makes it a separate method, not an override. Also ensure the method being called actually exists and is accessible on the declared type.

### 13.4 Singleton pattern in Java

A Singleton restricts a class to one shared instance exposed through a controlled access point.

**Thread-safe lazy initialization with double-checked locking:**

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

`volatile` is required for correct double-checked locking in Java. For many applications, an `enum` Singleton or the initialization-on-demand holder idiom is simpler and safer. Use the pattern only when a single shared instance is genuinely required.

### 13.5 Stack using a linked list [Python]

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

### 13.6 Abstract class in C#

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

# Part V — Interview revision system

## 14. Rapid-revision sheet

Use this section for a quick pass immediately before an interview.

### 14.1 Definitions in one line

| Topic | One-line answer |
|---|---|
| OOP | Organizes software around objects combining state and behaviour. |
| Class | A type/blueprint defining object structure and behaviour. |
| Object | A runtime instance with identity, state, and behaviour. |
| Method | An operation associated with a class or object. |
| Encapsulation | Bundles state and behaviour; controls access to preserve invariants. |
| Abstraction | Exposes essential operations while hiding implementation detail. |
| Inheritance | Derives a more specialized type from a base type (“is-a”). |
| Polymorphism | Uses a common contract with different implementations. |
| Overloading | Same method name, different parameter lists; compile-time selection. |
| Overriding | Subclass redefines an inherited instance method; runtime dispatch. |
| Association | Objects are related or use one another. |
| Aggregation | Weak whole–part relationship. |
| Composition | Strong whole–part ownership relationship. |
| Dynamic dispatch | Runtime selection of an overridden method. |
| Coupling | Degree of dependency between components. |
| Cohesion | How focused a component's responsibilities are. |
| Constructor | Initializes a newly created object. |
| Interface | A contract/capability that a class implements. |
| Abstract class | A non-instantiable base class that can share state and implementation. |
| `static` | Member belongs to the class, not an individual instance. |
| `final` variable | Can be assigned once; a referenced object may still be mutable. |
| `==` | Compares primitive values or object-reference identity. |
| `.equals()` | Checks logical equality as implemented by the class. |
| GC | Reclaims memory for unreachable objects; timing is not deterministic. |

### 14.2 Comparisons to memorize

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
| `StringBuilder` vs. `StringBuffer` | Mutable, unsynchronized vs. mutable, synchronized |
| `throw` vs. `throws` | Throw now vs. declare possible propagation |
| Checked vs. unchecked exception | Catch/declare requirement vs. no compiler catch/declare requirement |
| Java vs. C++ object cleanup | GC-managed memory vs. destructors/RAII-based lifetime management |

### 14.3 High-frequency Java rules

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

### 14.4 Common interview traps — correct the claim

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

### 14.5 If they ask X, reach for Y

| Interview prompt | Key point to say |
|---|---|
| What are the four pillars? | Encapsulation, abstraction, inheritance, polymorphism. |
| Most important distinction? | Abstraction hides implementation complexity; encapsulation protects internal state. |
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

## 15. Self-test and study plan

### 15.1 Core self-test — answer without looking

- [ ] Define OOP and explain when it is useful compared with procedural programming.
- [ ] Explain class, object, state, behaviour, and identity.
- [ ] Explain all four pillars with one software example each.
- [ ] Distinguish abstraction from encapsulation.
- [ ] Describe single, multilevel, hierarchical, multiple, and hybrid inheritance.
- [ ] Explain the diamond problem and how Java and C++ differ.
- [ ] Distinguish association, aggregation, and composition.
- [ ] Compare overloading, overriding, and operator overloading.
- [ ] Compare abstract classes and interfaces in modern Java.
- [ ] Explain constructors, constructor overloading, `this`, and `super`.
- [ ] Explain Java access modifiers, including package-private and `protected`.

### 15.2 Java self-test

- [ ] Explain `static`, `final`, `==`, and `.equals()`.
- [ ] Explain why Java is pass-by-value using an object-reference example.
- [ ] Explain the `equals()` / `hashCode()` contract.
- [ ] Explain shallow vs. deep copy.
- [ ] Compare `HashMap`, `Hashtable`, and `ConcurrentHashMap`.
- [ ] Choose between `ArrayList` and `LinkedList` and justify the complexity.
- [ ] Explain checked vs. unchecked exceptions and `throw` vs. `throws`.
- [ ] Explain try-with-resources and why GC does not close external resources.
- [ ] Explain String immutability, the string pool, `StringBuilder`, and `StringBuffer`.
- [ ] Predict the output of a method-overriding example and a field-hiding example.

### 15.3 Design / deeper follow-ups

- [ ] Explain coupling and cohesion with an example.
- [ ] State SOLID and explain at least two principles with examples.
- [ ] Explain Factory, Observer, Strategy, and Singleton at a high level.
- [ ] Discuss why composition is often preferred over deep inheritance.
- [ ] Explain Java vs. C++ differences in inheritance, dispatch, memory management, and operator overloading.
- [ ] Implement or explain a Singleton and a basic stack.

### 15.4 Suggested study order

**Pass 1 — Core concepts**

1. OOP definition; class vs. object.
2. Four pillars, especially abstraction vs. encapsulation.
3. Overloading vs. overriding.
4. Inheritance types and the diamond problem.
5. Abstract class vs. interface.
6. Association, aggregation, and composition.
7. Constructors, `this`, `super`, static members, and access modifiers.

**Pass 2 — Java language essentials**

8. Pass-by-value.
9. `equals()` / `hashCode()` / `toString()`.
10. Shallow vs. deep copy.
11. Exceptions and try-with-resources.
12. Collections and complexity.
13. String immutability and the string pool.

**Pass 3 — Design and deeper topics**

14. Dynamic dispatch and implementation concepts.
15. SOLID, cohesion, and coupling.
16. Common design patterns.
17. Java vs. C++ differences.

### 15.5 Final interview checklist

Before moving on from a topic, confirm that you can:

- Define it in one or two sentences.
- Explain why it exists / what problem it solves.
- Give a small example without reading.
- Compare it with the closest commonly confused concept.
- State one limitation, trade-off, or language-specific caveat.

---

## Notes on scope

This guide consolidates the uploaded notes. It keeps OOP fundamentals separate from adjacent Java interview topics (exceptions, collections, strings, and object methods), and labels C++, C#, and Python-specific material. The guide is a learning and revision reference; implementation details can vary by language version and runtime.
