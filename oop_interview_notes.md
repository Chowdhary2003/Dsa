# OOP Interview Guide for Software Engineers

> **Purpose:** A compact, interview-ready reference for learning, storing, and revising Object-Oriented Programming (OOP). Topics are grouped by concept rather than by the order of the original notes. Repeated questions have been merged.
>
> **Language note:** OOP concepts are mostly language-independent, but implementation details differ. Java is used for most examples because the source notes contain many Java questions. C++, C#, and Python-specific points are labelled explicitly.

## How to use this guide

1. **Learn:** Read the short answer, then understand the example and the caveat.
2. **Practice:** Explain each concept aloud in 30–60 seconds without reading.
3. **Revise:** Use the quick-revision sheet and self-test questions at the end.
4. **Interview:** Define the concept → explain why it matters → give an example → mention one trade-off or language-specific detail.

---

## 1. OOP foundations

### 1.1 What is OOP?

**Answer:** Object-Oriented Programming is a programming paradigm that organizes software around **objects**. An object combines **state** (data) and **behavior** (methods). A **class** defines the structure and behavior that its objects share.

OOP commonly uses four principles: **encapsulation, abstraction, inheritance, and polymorphism**.

**Example:** A `BankAccount` object has state such as `balance` and behavior such as `deposit()` and `withdraw()`.

### 1.2 What is a class?

A **class** is a blueprint or user-defined type that declares the data and operations its objects can have. It defines structure; it is not itself an individual account, car, or employee.

### 1.3 What is an object?

An **object** is a runtime instance of a class. It has:

- **State:** current field values.
- **Behavior:** operations it can perform.
- **Identity:** what distinguishes that particular object from other objects, even when their field values are equal.

### 1.4 Class vs. object

| Class | Object |
|---|---|
| Blueprint/type definition | Runtime instance of a class |
| Declares fields and methods | Holds actual state and uses those methods |
| Example: `Car` | Example: `myCar`, a particular Toyota Camry |

### 1.5 What is a method?

A **method** is a function associated with a class or object. It defines an operation or behavior. A class groups related data and methods; a method performs a particular task.

### 1.6 Why use OOP?

- **Modularity:** split a system into classes with clear responsibilities.
- **Encapsulation:** protect an object's state and enforce valid operations.
- **Reusability:** reuse behavior through composition, interfaces, or inheritance.
- **Extensibility:** add implementations behind stable abstractions.
- **Maintainability:** localize changes when responsibilities and boundaries are well designed.
- **Polymorphism:** work with different implementations through a common type or interface.

OOP does not automatically make software simpler or more maintainable. Poor class boundaries, deep inheritance, and unnecessary abstractions can make a system harder to change.

### 1.7 Procedural programming vs. OOP

| Procedural approach | Object-oriented approach |
|---|---|
| Organizes a program mainly around procedures/functions | Organizes a program around objects and their collaborations |
| Data is often passed between functions or stored separately | Data and related behavior can be grouped in objects |
| Reuse commonly comes from functions and modules | Reuse can come from functions, composition, interfaces, and inheritance |
| Can be a natural fit for data transformations and straightforward workflows | Can be a natural fit when a domain has meaningful stateful entities and relationships |

**Interview nuance:** Neither paradigm is universally better. Procedural code can be modular and reusable; OOP can be over-engineered. Choose the design that best fits the problem.

### 1.8 What are the basic features of OOP?

The standard four pillars are encapsulation, abstraction, inheritance, and polymorphism. Classes, objects, message/method calls, and modularity are also commonly discussed as supporting concepts.

---

## 2. The four pillars of OOP

### 2.1 Encapsulation

**Answer:** Encapsulation groups data and the methods that operate on it inside a class, while controlling how callers access or modify the object's internal state.

**Example:** A `BankAccount` keeps `balance` private and exposes `deposit()` and `withdraw()` methods that validate transactions. Callers cannot set the balance to an arbitrary value.

**Why it matters:** It protects invariants, reduces accidental misuse, and lets the implementation change without changing the public API.

### 2.2 Abstraction

**Answer:** Abstraction exposes the essential operations of a component while hiding the implementation details that callers do not need to know.

**Example:** A driver uses a car's steering wheel, brake, and accelerator without needing to understand the engine-control system.

**In code:** A `PaymentProcessor` interface might expose `pay(amount)`. A caller can use it without knowing whether the implementation talks to a card network, wallet, or test service.

### 2.3 Inheritance

**Answer:** Inheritance lets a class derive from another class, reusing and specializing accessible behavior and state from the parent class.

**Example:** `Car` and `Motorcycle` may derive from `Vehicle` and provide specialized behavior.

**Use carefully:** Inheritance models an **is-a** relationship. Prefer composition when a class merely needs to use another component's functionality or when inheritance would create tight coupling.

### 2.4 Polymorphism

**Answer:** Polymorphism lets code use a common type or interface while the actual object supplies the behavior appropriate to its implementation.

**Example:** A method accepts a `Shape` and calls `area()`. A `Circle` and a `Rectangle` each calculate their area differently.

### 2.5 One-line memory aid

| Pillar | Remember it as | Key question |
|---|---|---|
| Encapsulation | Protect the state | Who can change this data, and how? |
| Abstraction | Hide complexity | What does the caller need to know? |
| Inheritance | Extend a type | What genuinely is a kind of this parent? |
| Polymorphism | Substitute implementations | Can I call the same contract on different objects? |

### 2.6 Abstraction vs. encapsulation

| Abstraction | Encapsulation |
|---|---|
| Focuses on **what** a component exposes | Focuses on **how** data and implementation are packaged and access-controlled |
| Hides unnecessary implementation complexity | Protects internal state and enforces controlled access |
| Commonly expressed through interfaces and abstract classes | Commonly implemented with classes, access control, and methods |

They complement each other; they are not mutually exclusive techniques.

### 2.7 How can abstraction be achieved?

Common mechanisms include:

- **Interfaces:** define a contract that implementations provide.
- **Abstract classes and abstract methods:** define a shared base type with behavior that subclasses must complete.
- **Public APIs:** expose only the operations that callers need, keeping implementation details private.

### 2.8 What are the levels of data abstraction?

There is no single universal list used by every OOP language or interview. Broadly, abstraction can be viewed in layers: a high-level conceptual view of what a component does, a logical/design view of its responsibilities and relationships, and a lower-level implementation view of how it works. The key idea is to let each caller see only the level of detail it needs.

---

## 3. Inheritance and class relationships

### 3.1 What is inheritance?

Inheritance is a relationship in which a subclass derives from a superclass. The subclass can use accessible inherited members, add its own members, and specialize overridable methods.

**Terms:**

- **Superclass / base class / parent class:** the class being inherited from.
- **Subclass / derived class / child class:** the class that inherits.

### 3.2 Types of inheritance

| Type | Meaning |
|---|---|
| Single | One subclass derives from one base class. |
| Multilevel | A class derives from a class that itself derives from another class. |
| Hierarchical | Multiple subclasses derive from one base class. |
| Multiple | One class derives from more than one base class. |
| Hybrid | A combination of inheritance patterns. |
| Multipath | A derived class can reach a common ancestor through more than one inheritance path; this can create the diamond problem. |

**Language note:** Java classes support single inheritance, but a class can implement multiple interfaces. C++ supports multiple class inheritance. Python also supports multiple inheritance. The exact rules differ by language.

### 3.3 What is multiple inheritance?

Multiple inheritance means one class inherits from more than one parent class. It can combine capabilities, but it can also create ambiguity when parent classes provide members with the same name or share a common ancestor.

**Java:** A class cannot extend multiple classes. It can implement multiple interfaces.

### 3.4 What is the diamond problem?

The diamond problem occurs when a class inherits from two classes that both inherit from the same base class. The final class may have two paths to the shared ancestor, raising questions about which inherited member or state should be used.

Languages address this differently. C++ provides virtual inheritance to address shared-base duplication in relevant designs. Java avoids this specific class-inheritance problem by disallowing multiple class inheritance, though interfaces can still have default-method conflicts that must be resolved.

### 3.5 What are the limitations of inheritance?

- **Tight coupling:** subclasses depend on superclass design and behavior.
- **Rigid hierarchies:** later changes to the hierarchy can be difficult.
- **Complexity:** deep or broad hierarchies are harder to understand and test.
- **Fragile base class risk:** a change in a parent class can unintentionally affect subclasses.
- **Misuse for code reuse:** inheritance is a poor fit when the relationship is not truly “is-a.”

**Better design habit:** Prefer composition for a “has-a” relationship and use inheritance for a genuine substitutable “is-a” relationship.

### 3.6 What is a virtual function? [C++]

A **virtual function** is a base-class member function declared with `virtual` so that a call through a base pointer or reference can dispatch to the derived class's override at runtime.

It enables runtime polymorphism in C++.

### 3.7 What is a pure virtual function? [C++]

A pure virtual function is declared by assigning `= 0` in a C++ base class. A class with at least one pure virtual function is abstract and cannot be instantiated directly. A concrete derived class must implement the required pure virtual functions.

### 3.8 What is a friend function? [C++]

A **friend function** is not a member of a class, but the class grants it access to its private and protected members by declaring it with the `friend` keyword. Use it selectively because it grants access outside the class's normal member interface.

### 3.9 Class vs. structure

This comparison is language-dependent; do not give one universal answer.

- **C:** A `struct` groups fields; it does not have C++-style member functions or inheritance.
- **C++:** `class` and `struct` can both have data, methods, constructors, and inheritance. The main default difference is access: `class` members and inheritance are private by default; `struct` members and inheritance are public by default.
- **C#:** Both are user-defined types, but a `class` is a reference type and a `struct` is a value type, with other differences in inheritance and copying semantics.

---

## 4. Polymorphism, overloading, and overriding

### 4.1 What is polymorphism?

Polymorphism means “many forms”: a common operation or contract can produce different behavior depending on the implementation or the arguments used.

The two common interview categories are compile-time polymorphism and runtime polymorphism.

### 4.2 Method overloading

**Answer:** Method overloading means defining multiple methods with the same name in the same class (or accessible scope) but with different parameter lists. The compiler chooses the applicable overload using the call's argument types and other language rules.

**Java example:**

```java
class Calculator {
    int add(int a, int b) {
        return a + b;
    }

    double add(double a, double b) {
        return a + b;
    }
}
```

The methods share the name `add`, but their parameter types differ.

**Important:** In Java, changing only the return type does not create a valid overload. The parameter list must differ.

### 4.3 Method overriding

**Answer:** Method overriding occurs when a subclass provides a new implementation of an inherited instance method with a compatible signature. At runtime, Java dispatches an overridden method according to the actual object's class.

**Java example:**

```java
class Animal {
    void makeSound() {
        System.out.println("Some sound");
    }
}

class Dog extends Animal {
    @Override
    void makeSound() {
        System.out.println("Bark");
    }
}

class Demo {
    public static void main(String[] args) {
        Animal animal = new Dog();
        animal.makeSound(); // Bark
    }
}
```

The reference type is `Animal`, but the actual object is `Dog`, so the `Dog` implementation runs.

### 4.4 Overloading vs. overriding

| Overloading | Overriding |
|---|---|
| Same method name, different parameter list | Subclass redefines an inherited instance method |
| Usually occurs within the same class; inheritance is not required | Requires an inheritance relationship |
| Chosen at compile time using the call's arguments | Instance-method implementation is dispatched at runtime |
| Return type alone cannot distinguish overloads in Java | Return type must be compatible; Java allows covariant reference return types |
| Example: `add(int, int)` and `add(double, double)` | Example: `Dog.makeSound()` overrides `Animal.makeSound()` |

**Java caveats:** `private` methods are not overridden because they are not inherited; `static` methods are hidden rather than overridden; `final` methods cannot be overridden. An override cannot reduce the visibility of the inherited method.

### 4.5 Static vs. dynamic polymorphism

- **Static / compile-time:** the compiler resolves the call, as with method overloading.
- **Dynamic / runtime:** the implementation is selected at runtime based on the actual object, as with overridden instance methods.

### 4.6 What is operator overloading?

Operator overloading lets a programmer define how an operator behaves for a user-defined type.

**Example [C++]:** a `Complex` class may define `operator+` so two complex numbers can be added with `+`.

**Java:** Java does not support general user-defined operator overloading. The `+` operator has built-in behavior for numeric addition and string concatenation.

**C++ note:** Operators such as `.`, `.*`, `::`, and `?:` cannot be overloaded. The full list is language-specific.

---

## 5. Classes, constructors, and object lifecycle

### 5.1 What is a constructor?

A constructor initializes a newly created object. It establishes the object's initial state and may validate the values supplied during creation.

### 5.2 What is constructor overloading?

Constructor overloading means defining multiple constructors with different parameter lists so an object can be initialized in different ways.

**Java example:**

```java
class User {
    private final String name;
    private final int age;

    User(String name) {
        this(name, 0); // delegate to another constructor
    }

    User(String name, int age) {
        this.name = name;
        this.age = age;
    }
}
```

### 5.3 Common constructor terms — language-specific

| Term | Meaning / language note |
|---|---|
| No-argument constructor | A constructor that takes no arguments. In Java, the compiler supplies one only if no constructor is declared. |
| Default constructor | Often means the compiler-generated no-argument constructor; terminology varies by language. |
| Parameterized constructor | Accepts arguments to initialize object state. |
| Copy constructor | A C++ constructor that initializes an object from another object of the same class. Java does not provide a built-in copy-constructor mechanism, but a class can define one manually. |
| Private constructor | Restricts construction from outside the class; useful for controlled creation, factories, or some utility/singleton designs. |
| Static constructor | Supported in languages such as C#; used for one-time type initialization. Java uses static initialization blocks/field initializers rather than static constructors. |

### 5.4 What is constructor chaining?

Constructor chaining means one constructor invokes another constructor to reuse initialization logic.

- **Java `this(...)`:** calls another constructor in the same class.
- **Java `super(...)`:** calls a superclass constructor.

In Java, the constructor invocation must be the first statement in the constructor (subject to the language version's constructor rules).

### 5.5 What is a destructor? [C++]

A destructor is a special C++ member function that runs when an object is destroyed. It is commonly used to release resources owned by the object. Modern C++ often uses RAII and resource-managing types so cleanup is tied to object lifetime.

**Do not generalize this to Java:** Java does not provide deterministic object destructors. Use `try`-with-resources / `AutoCloseable` for resources that must be closed.

### 5.6 What is `finalize()` in Java?

`finalize()` was an old Java mechanism that could be invoked by the garbage collector before reclaiming an object. It is deprecated for removal and is unpredictable; it should not be used for cleanup. Prefer `try`-with-resources, explicit `close()`, or other deterministic resource-management techniques.

---

## 6. Java-focused interview questions

### 6.1 Abstract class vs. interface

| Abstract class | Interface |
|---|---|
| Can hold instance state and constructors | Cannot be instantiated and does not have ordinary per-object instance fields |
| Can contain abstract and concrete methods | Can define abstract methods and, in modern Java, `default`, `static`, and private helper methods |
| A class can extend only one class | A class can implement multiple interfaces |
| Useful for a related family of classes sharing state or implementation | Useful for defining a capability or contract across potentially unrelated classes |

**Rule of thumb:** Use an interface to describe what a type can do; use an abstract class when related subclasses should share state or common implementation.

### 6.2 Can an abstract class be instantiated?

No. An abstract class cannot be instantiated directly. A concrete subclass must implement its remaining abstract methods before its objects can be created. You can still declare a variable whose type is the abstract class and refer it to a concrete subclass object.

### 6.3 What is an interface?

An interface defines a contract that implementing classes agree to provide. In Java, interfaces can also include `default`, `static`, and private methods; therefore, the statement “an interface can contain only abstract methods” is outdated.

### 6.4 What does `==` vs. `.equals()` mean in Java?

- For **primitive values**, `==` compares values.
- For **object references**, `==` checks whether both references point to the same object.
- `.equals()` checks logical equality as defined by the class. The default implementation inherited from `Object` behaves like identity comparison; classes such as `String` override it to compare content.

**Example:** Use `a.equals(b)` for string content comparison when `a` is known to be non-null. Use `Objects.equals(a, b)` when either reference may be null.

### 6.5 What is the `final` keyword in Java?

| Applied to | Meaning |
|---|---|
| Variable | Can be assigned only once. If it refers to an object, the reference cannot be reassigned, but the object's mutable state may still change. |
| Method | Cannot be overridden by subclasses. |
| Class | Cannot be subclassed. |

**Interview trap:** A `final` reference does not automatically make the referenced object immutable.

### 6.6 What is a static method? Can it access instance variables?

A `static` method belongs to the class rather than to a particular object. It can directly access static members, but it cannot directly access instance fields or call instance methods because there is no implicit `this` object. It can access instance members through an explicit object reference.

### 6.7 What are the Java access modifiers?

| Modifier | Same class | Same package | Subclass outside package | Unrelated class outside package |
|---|---:|---:|---:|---:|
| `public` | Yes | Yes | Yes | Yes |
| `protected` | Yes | Yes | Yes, through the subclass access rules | No |
| package-private (no keyword) | Yes | Yes | No | No |
| `private` | Yes | No | No | No |

The `protected` rule across packages has details involving the subclass and the reference used; avoid reducing it to “any derived class can access it from anywhere.”

**Cross-language note:** `internal` and `protected internal` are C# access modifiers, not Java modifiers. C++ has a different access model and additional `friend` access.

### 6.8 What are the types of variables in Java?

**By where they are declared:**

- **Local variable:** declared inside a method, constructor, or block. It must be definitely assigned before use; it does not receive the same automatic default initialization as fields.
- **Instance variable:** a non-static field; each object has its own field value.
- **Static variable:** a class field shared by all instances of that class.

**By what they hold:**

- **Primitive variable:** stores a primitive value such as `int`, `double`, or `boolean`.
- **Reference variable:** stores a reference to an object (or `null`).

These are two different ways of classifying variables; for example, an instance variable may be a primitive or a reference.

### 6.9 `HashMap` vs. `ConcurrentHashMap`

| `HashMap` | `ConcurrentHashMap` |
|---|---|
| Not thread-safe for concurrent structural modification | Designed for concurrent access and updates |
| Allows one `null` key and multiple `null` values | Does not allow null keys or null values |
| Suitable when external synchronization is unnecessary, such as thread-confined use | Suitable for shared maps accessed by multiple threads |

**Important correction:** Do not describe modern `ConcurrentHashMap` simply as using “segment-level locking.” That description reflects older implementation designs. Its implementation uses more fine-grained concurrency techniques; rely on the documented thread-safety and API guarantees rather than memorizing an outdated internal mechanism.

### 6.10 What is garbage collection (GC) in Java?

Garbage collection is JVM-managed memory reclamation. The garbage collector identifies heap objects that are no longer reachable from the program's live references and reclaims their memory.

**Key points:**

- Developers generally do not manually free Java objects.
- An object being unused is not enough; it must be unreachable to be eligible for collection.
- The exact time of collection is not guaranteed.
- GC manages memory, not every external resource. Close files, sockets, and database connections explicitly, preferably with `try`-with-resources.

### 6.11 What is an exception?

An exception is an object representing an abnormal condition that interrupts the normal flow of a program. A program may catch and handle it or allow it to propagate.

### 6.12 What is exception handling?

Exception handling is the process of responding to exceptional conditions so the program can fail safely, recover where appropriate, or report a useful error. In Java, common keywords are `try`, `catch`, `finally`, and `throw`; `throws` declares exceptions a method may propagate.

### 6.13 `try`, `catch`, and `finally`

- **`try`:** encloses code that may throw an exception.
- **`catch`:** handles a matching exception type.
- **`finally`:** contains cleanup or follow-up code that normally runs whether or not an exception occurs.

`finally` is not an absolute guarantee under events such as JVM/process termination or a fatal runtime failure. For closing `AutoCloseable` resources, prefer try-with-resources.

### 6.14 Error vs. exception in Java

Both are subclasses of `Throwable`.

- **`Exception`:** conditions applications may catch and handle. Some are checked; runtime exceptions are unchecked.
- **`Error`:** serious problems generally outside normal application recovery, such as many JVM-level failures. Applications usually should not try to handle them as ordinary business errors.

### 6.15 Can a base-class method be called without creating a base-class object?

It depends on the method and language. In Java:

- A `static` method can be called using the class name; no instance is needed.
- An inherited instance method can be called on an instance of a subclass.
- A subclass can call an overridden superclass implementation with `super.method()` from an instance context.
- An instance method still needs an object on which to operate.

---

## 7. Design quality: coupling and cohesion

### 7.1 What is coupling?

Coupling is the degree of dependency between modules or classes.

- **Tight coupling:** components depend heavily on each other's concrete details. A change in one component is more likely to force changes elsewhere.
- **Loose coupling:** components depend on stable abstractions or small interfaces, making them easier to replace, test, and evolve.

**Why prefer lower coupling?** It generally improves testability, maintainability, and independent change.

### 7.2 What is cohesion?

Cohesion describes how strongly the responsibilities inside a module or class belong together.

**High cohesion** means a class has a focused, clear responsibility. It is generally easier to understand, test, and maintain.

**Memory aid:** Coupling is about dependencies **between** components; cohesion is about relatedness **within** a component.

### 7.3 What are the limitations or trade-offs of OOP?

- Can add unnecessary abstraction for small or data-oriented tasks.
- Poorly designed class hierarchies can increase complexity and coupling.
- Object models require design effort and can take time to evolve.
- Excessive indirection can make control flow harder to follow.
- OOP is not a replacement for testing, good architecture, or clear requirements.

---

## 8. Common interview code and output questions

### 8.1 Predict the output: dynamic dispatch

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

class Demo {
    public static void main(String[] args) {
        Animal value = new Dog();
        value.sound();
    }
}
```

**Output:** `Dog`

**Why:** Overridden instance methods use runtime dispatch based on the actual object (`Dog`), not merely the reference type (`Animal`).

### 8.2 Predict the output: field hiding

```java
class Arithmetic {
    final int value = 5;
}

class AdvancedArithmetic extends Arithmetic {
    final int value = 10;
}

class Demo {
    public static void main(String[] args) {
        Arithmetic ref = new AdvancedArithmetic();
        System.out.println(ref.value);
    }
}
```

**Output:** `5`

**Why:** Fields are hidden, not dynamically overridden. Field access is resolved using the reference's compile-time type (`Arithmetic`).

### 8.3 Visibility and overriding

A subclass cannot override a `public` superclass method with a `private` method because that would reduce access. The following is a compile-time error:

```java
class Parent {
    public void display() { }
}

class Child extends Parent {
    private void display() { } // Compile-time error: weaker access
}
```

**Related trap:** A `private` method in a parent is not inherited and therefore is not overridden by a same-signature method in a child. In the source notes' example, `Person.show()` is `private` but `MathsTeacher.show()` is annotated with `@Override`; that annotation causes a compile-time error because there is no inherited method to override. Removing `@Override` makes the child method a separate method, not an override. Also check that the method being called actually exists; a call to `node.show()` is invalid if neither the declared type nor its accessible members define `show()`.

### 8.4 Singleton pattern in Java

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

`volatile` is required for correct double-checked locking in Java. For many applications, an `enum` singleton or the initialization-on-demand holder idiom is simpler and safer. Use the pattern only when a single shared instance is genuinely required.

### 8.5 Stack using a linked list [Python]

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

Both `push` and `pop` take **O(1)** time because they operate at the head of the list.

### 8.6 Abstract class in C#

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

## 9. Short answers to common follow-up questions

### Are there OOP languages?

Many languages support OOP, including Java, C++, C#, Python, Ruby, JavaScript, Scala, and PHP. Some are multi-paradigm languages and support procedural or functional styles as well. Simula is commonly cited as an early object-oriented language.

### Can a class implement more than one interface in Java?

Yes. A Java class can extend one class and implement multiple interfaces.

### Can constructors be overridden?

No. Constructors are not inherited, so they cannot be overridden. They can be overloaded.

### Can static methods be overridden in Java?

No. A subclass can declare a static method with the same signature, which is method hiding rather than runtime overriding.

### Can a final class be inherited?

No. A Java class declared `final` cannot be subclassed.

### Can a final object be modified?

A `final` reference cannot point to a different object after assignment, but the referenced object may still be mutable.

### Does Java support multiple inheritance?

Not for classes. Java supports multiple interface implementation.

### Does garbage collection prevent all memory/resource leaks?

No. Objects that remain reachable unintentionally can accumulate, and external resources still need explicit cleanup.

---

## 10. Last-minute revision sheet

| Topic | 1-line answer |
|---|---|
| OOP | Organizes software around objects that combine state and behavior. |
| Class | A type/blueprint that defines fields and methods. |
| Object | A runtime instance with state, behavior, and identity. |
| Encapsulation | Bundles state and behavior and controls access to internal state. |
| Abstraction | Exposes essential behavior while hiding implementation details. |
| Inheritance | Derives a specialized class from a base class. |
| Polymorphism | Uses one contract or operation with multiple implementations. |
| Overloading | Same method name, different parameter lists; resolved at compile time. |
| Overriding | Subclass replaces an inherited instance-method implementation; dispatched at runtime. |
| Abstract class | A non-instantiable base class that can share state and implementation. |
| Interface | A contract/capability that a class implements. |
| Constructor | Initializes a new object. |
| `static` | Member belongs to the class, not an individual instance. |
| `final` variable | Can be assigned once; referenced object may still be mutable. |
| `==` | Compares primitive values or object-reference identity. |
| `.equals()` | Checks logical equality as implemented by the class. |
| GC | Reclaims memory for unreachable objects; timing is not deterministic. |
| Coupling | Dependency between components; lower is generally easier to change. |
| Cohesion | How closely a component's responsibilities fit together; higher is generally better. |

### High-value distinctions to memorize

1. **Overloading vs. overriding:** parameter list / compile time vs. inherited method / runtime dispatch.
2. **Abstraction vs. encapsulation:** hide implementation complexity vs. protect and control internal state.
3. **Abstract class vs. interface:** shared base state/implementation vs. contract/capability.
4. **`==` vs. `.equals()`:** identity/reference comparison vs. logical equality.
5. **`HashMap` vs. `ConcurrentHashMap`:** not thread-safe vs. designed for concurrent access; null handling differs.
6. **Coupling vs. cohesion:** dependencies between modules vs. focus within a module.
7. **Overriding vs. field hiding:** instance methods use runtime dispatch; fields are resolved by reference type.

---

## 11. Self-test checklist

Try answering each without looking at the notes. Mark a topic for revision if your answer takes more than one minute or misses the “why.”

- [ ] Define OOP and explain when it is useful compared with procedural programming.
- [ ] Explain all four pillars with one software example each.
- [ ] Distinguish abstraction from encapsulation.
- [ ] Explain class, object, state, behavior, and identity.
- [ ] Describe single, multilevel, hierarchical, multiple, and hybrid inheritance.
- [ ] Explain the diamond problem and how Java and C++ differ.
- [ ] Compare overloading, overriding, and operator overloading.
- [ ] Compare abstract classes and interfaces in modern Java.
- [ ] Explain constructor overloading and constructor chaining.
- [ ] Explain Java access modifiers, including package-private and `protected`.
- [ ] Explain `static`, `final`, `==`, and `.equals()`.
- [ ] Compare `HashMap` and `ConcurrentHashMap`.
- [ ] Explain garbage collection and why it does not replace resource cleanup.
- [ ] Explain exceptions, errors, `try`, `catch`, and `finally`.
- [ ] Explain coupling, cohesion, and why composition is often preferred over deep inheritance.
- [ ] Predict the output of a method-overriding example and a field-hiding example.
- [ ] Implement or explain a Singleton and a basic stack.

---

## Notes on cleanup and accuracy

The source notes contained repeated questions, mixed-language examples, and several statements that are too broad or outdated. This version consolidates duplicates and makes language boundaries explicit. In particular:

- Modern Java interfaces are not limited to abstract methods.
- Modern `ConcurrentHashMap` should not be summarized as simply using segment-level locking.
- Java has no C++-style copy constructor or deterministic destructor, and it uses static initialization blocks rather than static constructors.
- Java `finalize()` is deprecated for removal and should not be used for cleanup.
- Procedural programming can also be modular and reusable; OOP is not automatically easier or better.
- Access modifiers, struct/class behavior, multiple inheritance, and operator overloading vary by language.
- Field access is not polymorphic in Java; overridden instance methods are.
