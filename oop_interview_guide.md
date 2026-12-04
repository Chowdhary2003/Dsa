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

