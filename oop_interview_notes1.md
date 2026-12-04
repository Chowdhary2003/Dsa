# Object-Oriented Programming (OOP) --- Interview Notes

> **Audience:** Software engineers / developers\
> **Language focus:** Java, with Java--C++ comparisons where useful\
> **Purpose:** Understand the concepts, explain them clearly, and revise
> quickly.

## How to use these notes

1.  **Learn the model:** Sections 1--4 establish the vocabulary and four
    pillars.
2.  **Practise explaining:** Use the interview-ready summaries and
    examples.
3.  **Revise comparisons:** Focus on the tables and common traps.
4.  **Go deeper when needed:** Collections, exceptions, strings, SOLID,
    and patterns are supporting Java/design topics---not OOP pillars.

**Terminology:** The standard term is *object-oriented programming
(OOP)*. "OOPS" is commonly used informally, but "Object-Oriented
Programming System" is not a separate programming paradigm.

------------------------------------------------------------------------

# 1. OOP fundamentals

## 1.1 What is OOP?

Object-oriented programming is a programming paradigm that organizes
software around **objects**. An object combines:

-   **State:** data stored in fields/properties.
-   **Behaviour:** operations exposed through methods.

OOP helps model a domain as collaborating objects, manage complexity,
and make code easier to extend and maintain. It does not mean every
program must represent a real-world object.

**Interview answer:**\
"OOP is a programming paradigm in which we structure software around
objects that combine state and behaviour. Classes define the structure
and behaviour; objects are runtime instances of those classes."

## 1.2 Class vs object

-   **Class:** a type or blueprint that defines fields and methods.
-   **Object:** a particular instance of a class, with its own identity
    and state.

``` java
class Car {
    String model;

    void drive() {
        System.out.println(model + " is driving");
    }
}

Car car = new Car();       // object / instance
car.model = "Swift";
car.drive();
```

## 1.3 Why use OOP?

-   **Modularity:** split a system into objects with clear
    responsibilities.
-   **Encapsulation:** protect invariants and control access to state.
-   **Reuse:** reuse behaviour through composition, interfaces, and
    inheritance.
-   **Extensibility:** add implementations behind stable abstractions.
-   **Maintainability and testability:** isolate responsibilities and
    dependencies.

Avoid claiming OOP automatically makes code secure, reusable, or easy to
maintain. Those benefits depend on the design.

## 1.4 Main building blocks and features

-   Classes and objects
-   Fields and methods
-   Encapsulation and abstraction
-   Inheritance and polymorphism
-   Object relationships (association, aggregation, composition)
-   Message passing / method calls between objects

## 1.5 Who is the father of OOP?

**Alan Kay** is commonly credited with coining the term
"object-oriented" and is often called the father of OOP. The history is
broader: languages and ideas such as Simula, Smalltalk, and the work of
several researchers contributed to the paradigm.

------------------------------------------------------------------------

# 2. The four pillars of OOP

The four commonly taught pillars are **encapsulation, abstraction,
inheritance, and polymorphism**.

## 2.1 Encapsulation --- bundle state and control access

Encapsulation groups data and the methods that operate on it, while
controlling how the state can be accessed or changed.

``` java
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

**Example:** A bank account does not let callers assign any arbitrary
balance; it exposes operations that preserve its rules.

**Remember:** Encapsulation is not simply "generate getters and
setters." A setter that permits every possible value may expose state
without protecting its invariants.

## 2.2 Abstraction --- expose essentials, hide implementation

Abstraction presents a simple contract while hiding implementation
details that callers do not need to know.

``` java
interface PaymentMethod {
    void pay(double amount);
}

class CardPayment implements PaymentMethod {
    @Override
    public void pay(double amount) {
        // Validate and process a card payment
    }
}
```

**Example:** A caller invokes `pay()` without needing to know the
payment processor's internal workflow.

Common Java mechanisms: interfaces and abstract classes.

## 2.3 Inheritance --- derive an "is-a" type

Inheritance lets a subclass derive accessible state and behaviour from a
superclass, then specialize or extend it.

``` java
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

**Example:** A `Dog` is an `Animal`, so it can use the behaviour defined
by `Animal`.

Use inheritance when the subtype genuinely satisfies the parent type's
contract. Prefer composition when the relationship is "has-a" or when
inheritance creates tight coupling.

## 2.4 Polymorphism --- one contract, different behaviour

Polymorphism allows code to use a common type or method contract while
different implementations provide different behaviour.

``` java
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

Two commonly taught forms:

-   **Compile-time polymorphism:** method overloading.
-   **Runtime polymorphism:** overridden instance methods selected
    through dynamic dispatch.

## 2.5 The most-asked trap: abstraction vs encapsulation

  -----------------------------------------------------------------------
  Point                   Abstraction             Encapsulation
  ----------------------- ----------------------- -----------------------
  Main question           What should a caller    How is state bundled
                          see?                    and protected?

  Hides                   Implementation          Internal state /
                          complexity              representation

  Focus                   Contract and design     State integrity and
                                                  access

  Java mechanisms         Interfaces, abstract    Classes, access
                          classes                 control, methods

  Example                 Call `pay()` without    Prevent invalid balance
                          knowing payment         updates
                          internals               
  -----------------------------------------------------------------------

**Memory hook:** Abstraction hides unnecessary complexity; encapsulation
protects an object's internal state. They are related, but not the same.

------------------------------------------------------------------------

# 3. Polymorphism: overloading and overriding

## 3.1 Method overloading --- compile-time selection

Methods share a name but have different parameter lists (different
number, types, or order of parameters). The compiler selects the
applicable overload using the declared argument types.

``` java
class Printer {
    void print(int value) {
        System.out.println(value);
    }

    void print(String value) {
        System.out.println(value);
    }
}

Printer p = new Printer();
p.print(10);       // int overload
p.print("hello");  // String overload
```

-   Usually occurs in the same class, but can also occur across
    inherited methods.
-   Changing only the return type does **not** create a valid overload.
-   Inheritance is not required.

## 3.2 Method overriding --- runtime dispatch

A subclass provides an implementation of an inherited instance method
with a compatible signature.

``` java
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

The method implementation is selected using the actual object at
runtime.

Important rules in Java:

-   The method signature must match (with Java's overriding rules).
-   The return type must be the same or covariant (a subtype).
-   Visibility cannot be reduced.
-   `@Override` helps the compiler detect mistakes.
-   `static`, `private`, and `final` methods are not overridden in the
    usual runtime-polymorphic sense: static methods are hidden; private
    methods are not inherited as overridable methods; final methods
    cannot be overridden.

## 3.3 Overloading vs overriding

  -----------------------------------------------------------------------
  Point                   Overloading             Overriding
  ----------------------- ----------------------- -----------------------
  Purpose                 Same method name,       Subclass specializes
                          different parameters    inherited behaviour

  Parameters              Must differ             Must match

  Inheritance             Not required            Requires subtype
                                                  relationship

  Selection               Compile time            Runtime for virtual
                                                  instance dispatch

  Polymorphism label      Compile-time            Runtime

  Example                 `print(int)` /          `Dog.speak()` replaces
                          `print(String)`         `Animal.speak()`
  -----------------------------------------------------------------------

**Interview one-liner:** "Overloading is resolved at compile time from
the method arguments; overriding is dispatched at runtime based on the
actual object."

## 3.4 Dynamic dispatch and vtables

**Dynamic dispatch** is the runtime process of selecting the overridden
instance method for the actual object.

A **virtual method table (vtable)** is a common implementation technique
in languages/runtimes such as C++. Many JVM implementations use method
tables or equivalent mechanisms, but the Java Virtual Machine
specification does not require a literal vtable layout.

For interviews, explain the concept rather than claiming every object
literally stores a vtable pointer.

## 3.5 Upcasting and downcasting

``` java
Animal animal = new Dog(); // upcasting: Dog reference viewed as Animal

if (animal instanceof Dog) {
    Dog dog = (Dog) animal; // checked downcast
}
```

-   **Upcasting:** subclass to superclass; safe and common.
-   **Downcasting:** superclass reference to a subclass; only valid if
    the object really is that subtype. An invalid cast throws
    `ClassCastException`.
-   Prefer polymorphic methods over repeated downcasts.

------------------------------------------------------------------------

# 4. Classes, constructors, and object lifecycle (Java)

## 4.1 Constructors

A constructor initializes a newly created object.

-   Has the same name as the class.
-   Has no return type---not even `void`.
-   Can be overloaded.
-   Is not inherited and cannot be overridden.

``` java
class User {
    private String name;

    User() {
        this("Guest");
    }

    User(String name) {
        this.name = name;
    }
}
```

### Default vs no-argument constructor

-   If a class declares **no constructor**, Java provides a default
    no-argument constructor.
-   If you declare any constructor, Java does not automatically add that
    default constructor.
-   A programmer-written no-argument constructor is simply a no-argument
    constructor; it is not the compiler-provided default constructor.

## 4.2 `this` and `super`

-   `this` refers to the current object.
-   `this(...)` calls another constructor in the same class.
-   `super` refers to the superclass portion of the current object.
-   `super(...)` calls a superclass constructor.
-   `super.method()` invokes the superclass implementation where
    accessible.

A `this(...)` or `super(...)` constructor invocation must be the first
statement in a constructor. A constructor cannot invoke both directly;
constructor chaining can pass through another constructor.

``` java
class Person {
    String name;

    Person(String name) {
        this.name = name;
    }
}

class Employee extends Person {
    Employee(String name) {
        super(name);
    }
}
```

## 4.3 Destructors and cleanup

-   **C++:** supports destructors (`~ClassName()`), which run when an
    object's lifetime ends.
-   **Java:** has garbage collection, not deterministic C++-style
    destructors. Do not rely on garbage collection to close files,
    sockets, or database connections.
-   Use `try-with-resources` for `AutoCloseable` resources, or
    explicitly call `close()` when appropriate.
-   Java finalization is deprecated for removal and should not be used
    for resource management.

------------------------------------------------------------------------

# 5. Inheritance types and the diamond problem

## 5.1 Common inheritance shapes

  ------------------------------------------------------------------------------------
  Type                    Shape                   Example
  ----------------------- ----------------------- ------------------------------------
  Single                  One parent → one child  `Dog extends Animal`

  Multilevel              A chain                 `Puppy extends Dog extends Animal`

  Hierarchical            One parent → many       `Dog` and `Cat` extend `Animal`
                          children                

  Multiple                One child → multiple    A class inherits from two classes
                          parents                 

  Hybrid                  Combination of shapes   A design combining multiple forms
  ------------------------------------------------------------------------------------

Java classes support single, multilevel, and hierarchical inheritance.
Java does not support multiple inheritance of classes, but a class can
implement multiple interfaces. C++ supports multiple inheritance of
classes.

## 5.2 The diamond problem

Imagine `B` and `C` both inherit from `A`, and `D` inherits from both
`B` and `C`. `D` may encounter ambiguity about which inherited
implementation or base-class subobject should be used.

-   **C++:** permits multiple class inheritance. Virtual inheritance can
    ensure that a most-derived object contains one shared virtual base
    subobject.
-   **Java:** avoids multiple inheritance of classes. A class can
    implement multiple interfaces. If unrelated interfaces provide
    conflicting default methods, the implementing class must resolve the
    conflict by overriding the method; it can explicitly call
    `InterfaceName.super.method()` where permitted.

------------------------------------------------------------------------

# 6. Abstract class vs interface (Java)

Both support abstraction and define types that other classes can
implement or extend. Neither can be instantiated directly.

  -----------------------------------------------------------------------
  Feature                 Abstract class          Interface
  ----------------------- ----------------------- -----------------------
  Declaration             `abstract class`        `interface`

  Constructors            Yes                     No

  Instance fields         Yes                     No

  Constants               Can have them           Fields are implicitly
                                                  `public static final`

  Methods                 Abstract and concrete   Abstract, `default`,
                          methods                 `static`, and private
                                                  helper methods (modern
                                                  Java)

  Inheritance count       A class extends one     A class can implement
                          class                   multiple interfaces

  Typical purpose         Shared state and        A capability or
                          implementation for      contract that different
                          related classes         classes can implement
  -----------------------------------------------------------------------

**Choose an abstract class when:** closely related classes need shared
state, constructors, or common implementation.

**Choose an interface when:** you want to define a capability/contract
that potentially unrelated classes can implement, or allow a class to
implement multiple contracts.

``` java
abstract class Vehicle {
    protected int speed;

    abstract void move();

    void stop() {
        speed = 0;
    }
}

interface Chargeable {
    void charge();
}
```

------------------------------------------------------------------------

# 7. Object relationships: association, aggregation, composition

All three describe relationships between objects. Aggregation and
composition are commonly treated as specialized forms of association.

  -----------------------------------------------------------------------
  Relationship      Meaning           Ownership /       Example
                                      lifecycle         
  ----------------- ----------------- ----------------- -----------------
  Association       Objects know      No ownership      Teacher uses a
                    about or use each implied           whiteboard
                    other                               

  Aggregation       Weak whole--part  Part can exist    Department has
                    relationship      independently of  teachers
                                      the whole         

  Composition       Strong            Whole             House has rooms
                    whole--part       owns/manages the  
                    relationship      part's lifecycle  
                                      conceptually      
  -----------------------------------------------------------------------

### UML notation

-   Association: ordinary line.
-   Aggregation: hollow diamond at the aggregate (whole) end.
-   Composition: filled diamond at the composite (whole) end.

**Important nuance:** "The child always dies when the parent dies" is a
simplified teaching rule, not a universal runtime law. Composition
expresses strong ownership/lifecycle responsibility in the model. An
`Engine` can exist independently in real life; whether a particular
software design models it as composition depends on ownership and
lifecycle semantics.

**Memory hook:** Association = related; aggregation = weak has-a;
composition = strong ownership.

------------------------------------------------------------------------

# 8. Binding, static members, and access modifiers

## 8.1 Static vs dynamic binding

**Binding** connects a method call to the implementation that will
execute.

-   **Static / early binding:** resolved at compile time. Examples
    include overloaded methods and static method calls.
-   **Dynamic / late binding:** overridden instance methods are selected
    at runtime based on the actual object.

In Java, `private`, `static`, and `final` methods are not dynamically
overridden in the usual sense. Static methods are **hidden**, not
overridden.

## 8.2 Static members

Static members belong to the class rather than to an individual
instance.

``` java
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

-   One class-level variable is shared by instances.
-   A static method can be called using the class name.
-   A static method cannot directly access instance fields or call
    instance methods without an object reference.
-   Static methods are hidden, not overridden. The selected static
    method depends on the compile-time type/reference.

## 8.3 Access modifiers: Java vs C++

  -----------------------------------------------------------------------
  Modifier                Java                    C++
  ----------------------- ----------------------- -----------------------
  `private`               Accessible within the   Accessible to class
                          declaring top-level     members and friends
                          class (including its    
                          nested-class access     
                          rules)                  

  Package-private (no     Accessible within the   No equivalent package
  modifier)               same package            access level

  `protected`             Same package, plus      Class and derived-class
                          qualifying subclass     access, subject to C++
                          access                  rules

  `public`                Accessible wherever the Publicly accessible
                          declaring type/member   
                          is accessible           
  -----------------------------------------------------------------------

C++ also has a default-access distinction: `class` members are private
by default; `struct` members are public by default. Java class members
are package-private by default when no access modifier is written.

------------------------------------------------------------------------

# 9. Java language fundamentals often mixed into OOP interviews

These are not pillars of OOP, but they commonly appear in the same
interview round.

## 9.1 Java is always pass-by-value

Java always passes a copy of the argument.

-   For a primitive, the copied value is the primitive value.
-   For an object, the copied value is the reference. The method can
    mutate the referenced object, but reassigning its local reference
    does not reassign the caller's variable.

``` java
class Dog {
    String name;
}

void rename(Dog dog) {
    dog.name = "Bruno"; // caller sees the object's changed state
}

void replace(Dog dog) {
    dog = new Dog();   // caller's reference is unchanged
}
```

**Interview trap:** Java is not pass-by-reference.

## 9.2 `Object` methods: `equals`, `hashCode`, `toString`

Every Java class ultimately inherits from `Object`.

-   `equals(Object)`: defines logical equality. The default
    implementation compares object identity.
-   `hashCode()`: returns an integer used by hash-based collections.
-   `toString()`: returns a string representation.

**Contract:** If two objects are equal according to `equals()`, they
must return the same `hashCode()`. The reverse is not required: hash
collisions are possible.

If you override `equals()`, override `hashCode()` consistently
too---especially when objects are used as `HashMap` keys or stored in
`HashSet`.

## 9.3 Shallow copy vs deep copy

-   **Shallow copy:** copies the outer object, but referenced nested
    objects are shared.
-   **Deep copy:** also copies the relevant nested mutable objects, so
    the copy is independent to the intended depth.

``` text
Shallow: copy ──┐
                ├──> same nested object
Original ───────┘

Deep:    copy ─────> copied nested object
Original ──────────> original nested object
```

The required copy depth depends on the object graph and whether
referenced objects are mutable or intentionally shared.

## 9.4 Error vs exception

Both derive from `Throwable`.

-   **Error:** serious JVM or environment problem, such as
    `OutOfMemoryError` or `StackOverflowError`. Applications generally
    should not try to recover from most errors.
-   **Exception:** conditions an application may handle, such as
    `IOException` or `IllegalArgumentException`.

Do not describe every exception as recoverable; whether recovery is
sensible depends on the failure.

------------------------------------------------------------------------

# 10. Exception handling (Java)

## 10.1 Throwable hierarchy

``` text
Throwable
├── Error
└── Exception
    ├── Checked exceptions (except RuntimeException and its subclasses)
    └── RuntimeException
        └── Unchecked exceptions
```

-   **Checked exceptions:** compiler requires the code to catch them or
    declare them with `throws`. Examples: `IOException`, `SQLException`.
-   **Unchecked exceptions:** `RuntimeException` and its subclasses;
    compiler does not require catch/declare. Examples:
    `NullPointerException`, `IllegalArgumentException`,
    `IndexOutOfBoundsException`.

A useful design guideline: use checked exceptions when callers can
reasonably be expected to handle or declare the condition; use unchecked
exceptions for programming errors or conditions that callers generally
cannot usefully recover from. This is a guideline, not an absolute law.

## 10.2 `throw` vs `throws`

  ------------------------------------------------------------------------------------------------------
  Keyword                 Meaning                 Example
  ----------------------- ----------------------- ------------------------------------------------------
  `throw`                 Actually throws an      `throw new IllegalArgumentException("Invalid age");`
                          exception object        

  `throws`                Declares exceptions a   `void read() throws IOException`
                          method may propagate    
  ------------------------------------------------------------------------------------------------------

**Memory hook:** `throw` fires; `throws` declares.

## 10.3 `try`, `catch`, `finally`

-   `try`: encloses code that may throw.
-   `catch`: handles a matching exception.
-   `finally`: normally executes as control leaves the `try`/`catch`,
    including when a return is pending.
-   `finally` is not absolutely guaranteed: for example, abrupt JVM
    termination or process/machine failure can prevent it from running.

``` java
try {
    readFile();
} catch (IOException e) {
    System.err.println("Could not read file");
} finally {
    System.out.println("Cleanup");
}
```

Prefer **try-with-resources** for resources implementing
`AutoCloseable`:

``` java
try (BufferedReader reader =
         new BufferedReader(new FileReader("input.txt"))) {
    System.out.println(reader.readLine());
}
```

The resource is closed automatically, including when an exception
occurs.

## 10.4 Custom exceptions

Extend `Exception` for a checked custom exception, or `RuntimeException`
for an unchecked one.

``` java
class InsufficientBalanceException extends RuntimeException {
    InsufficientBalanceException(String message) {
        super(message);
    }
}

if (amount > balance) {
    throw new InsufficientBalanceException("Insufficient balance");
}
```

Use a domain-specific exception when it makes an error clearer to
callers or supports meaningful handling. Avoid creating custom exception
classes without a real benefit.

------------------------------------------------------------------------

# 11. Java Collections essentials

Collections are a frequent Java interview topic, although they are not
themselves OOP principles.

## 11.1 `ArrayList` vs `LinkedList`

  -----------------------------------------------------------------------
  Point                   `ArrayList`             `LinkedList`
  ----------------------- ----------------------- -----------------------
  Backing structure       Resizable array         Doubly linked list

  Indexed access          O(1)                    O(n)

  Append                  Amortized O(1)          O(1)

  Insert/remove in middle O(n), due to shifting   O(1) once the target
                                                  node/position is known;
                                                  finding it is O(n)

  Memory                  Usually lower overhead  Higher overhead per
                                                  element

  Typical choice          General-purpose list;   Deque operations or
                          reads/index access      when node-based
                                                  insertion/removal is
                                                  useful
  -----------------------------------------------------------------------

**Default choice:** `ArrayList` for most list use cases. `LinkedList` is
not automatically faster for middle insertion because locating the
position still takes time.

## 11.2 `HashMap` vs `Hashtable` vs `ConcurrentHashMap`

  ---------------------------------------------------------------------------
  Point             `HashMap`         `Hashtable`       `ConcurrentHashMap`
  ----------------- ----------------- ----------------- ---------------------
  Thread-safe       No                Yes; synchronized Yes; designed for
                                      methods           concurrent access

  Null key/value    One null key;     No null keys or   No null keys or
                    null values       values            values
                    allowed                             

  Status            Common            Legacy class      Preferred concurrent
                    general-purpose                     map for many use
                    map                                 cases
  ---------------------------------------------------------------------------

`ConcurrentHashMap` does not simply "lock small segments" in all modern
implementations. Its concurrency mechanisms vary by Java version and
implementation. The important point is that it is designed to support
concurrent access more scalably than synchronizing every operation on a
`Hashtable`.

## 11.3 What backs common collections?

  -----------------------------------------------------------------------
  Collection                          Core implementation / property
  ----------------------------------- -----------------------------------
  `HashSet`                           Uses a `HashMap` internally;
                                      elements are map keys

  `LinkedHashMap`                     Hash table plus linked ordering;
                                      normally insertion order

  `LinkedHashSet`                     Hash-based set that preserves
                                      insertion order

  `TreeMap`                           Red-black tree; keys sorted

  `TreeSet`                           Sorted set, backed by a `TreeMap`
  -----------------------------------------------------------------------

Typical complexity (average case where applicable):

-   `HashMap` / `HashSet`: expected O(1) basic operations with a good
    hash distribution.
-   `TreeMap` / `TreeSet`: O(log n) basic operations.
-   `LinkedHashMap` / `LinkedHashSet`: expected O(1) basic operations,
    with ordering overhead.

## 11.4 How do `HashMap` and `HashSet` use `hashCode()` and `equals()`?

1.  `hashCode()` helps locate a bucket.
2.  `equals()` distinguishes matching keys/elements within that bucket.
3.  Equal objects must have equal hash codes.
4.  A key's equality/hash-relevant state should not change while it is
    stored in a hash-based collection.

------------------------------------------------------------------------

# 12. String immutability and the String pool

Java `String` objects are immutable: once created, their contents cannot
change. Operations such as `concat()` return a new string rather than
modifying the original.

Why immutability is useful:

-   **Safe sharing:** multiple parts of a program can share a string
    without worrying that another part will mutate it.
-   **Hash-based collections:** a string's hash value remains stable,
    making it a reliable map key.
-   **String pool:** identical string literals can reuse pooled
    instances safely.
-   **Security and reliability:** immutable values reduce risks caused
    by unexpected mutation across API boundaries.

`String` is final, and its immutability is enforced by its
implementation---not merely by the `final` keyword.

## `StringBuilder` vs `StringBuffer`

  Type              Mutable   Thread safety
  ----------------- --------- ------------------
  `StringBuilder`   Yes       Not synchronized
  `StringBuffer`    Yes       Synchronized

Use `StringBuilder` for repeated string construction in ordinary
single-threaded code. Use `StringBuffer` only when its synchronized
behaviour is specifically needed; synchronization does not automatically
make a multi-step operation logically atomic.

------------------------------------------------------------------------

# 13. Good design: SOLID, cohesion, coupling

These are design principles, not additional pillars of OOP.

## 13.1 SOLID

  -----------------------------------------------------------------------
  Letter                  Principle               Interview-ready meaning
  ----------------------- ----------------------- -----------------------
  S                       Single Responsibility   A class/module should
                          Principle               have one coherent
                                                  responsibility and one
                                                  main reason to change.

  O                       Open/Closed Principle   Be open to extension
                                                  while avoiding
                                                  unnecessary
                                                  modification of stable
                                                  existing code.

  L                       Liskov Substitution     A subtype should be
                          Principle               usable wherever its
                                                  base type is expected
                                                  without breaking
                                                  correctness or
                                                  behavioural
                                                  expectations.

  I                       Interface Segregation   Prefer small, focused
                          Principle               interfaces over large
                                                  interfaces clients do
                                                  not fully use.

  D                       Dependency Inversion    High-level policy
                          Principle               should depend on
                                                  abstractions, not
                                                  directly on low-level
                                                  details.
  -----------------------------------------------------------------------

## 13.2 Cohesion vs coupling

-   **Cohesion:** how closely the responsibilities inside a module/class
    belong together. Aim for high cohesion.
-   **Coupling:** how strongly one module depends on another. Aim for
    low, deliberate coupling.

**Memory hook:** High cohesion, low coupling.

------------------------------------------------------------------------

# 14. Common design patterns to recognize

A design pattern is a reusable approach to a recurring design
problem---not a ready-made implementation that must always be used.

  -----------------------------------------------------------------------
  Pattern                 Core idea               Example
  ----------------------- ----------------------- -----------------------
  Singleton               Restricts a class to    A process-wide
                          one shared instance     configuration object

  Factory                 Encapsulates object     Create a payment
                          creation and chooses an processor based on
                          implementation          payment type

  Observer                Subscribers are         UI event listeners
                          notified when a subject 
                          changes                 

  Strategy                Makes an                Swap pricing or sorting
                          algorithm/behaviour     strategies
                          interchangeable         
  -----------------------------------------------------------------------

**Singleton caution:** A global shared instance can introduce hidden
dependencies and testing difficulties. Consider dependency injection or
an ordinary scoped object before choosing Singleton. If using Singleton
in Java, account for concurrency and safe initialization.

------------------------------------------------------------------------

# 15. Java vs C++: OOP comparison

  -----------------------------------------------------------------------
  Feature                 Java                    C++
  ----------------------- ----------------------- -----------------------
  Multiple class          Not supported; multiple Supported
  inheritance             interfaces are          
                          supported               

  Dynamic dispatch        Instance methods are    Base-class methods
                          virtual by default      generally need
                          unless restricted       `virtual` for runtime
                          (e.g. `static`,         polymorphism
                          `private`, `final`)     

  Memory management       Garbage collection for  Manual management is
                          memory                  possible; RAII and
                                                  smart pointers are
                                                  common

  Destructor              No deterministic        Has destructors
                          C++-style destructor    

  Interface construct     `interface` keyword     Commonly modelled using
                                                  abstract classes with
                                                  pure virtual functions

  Operator overloading    User-defined operator   Supported
                          overloading is not      
                          supported               

  Pointers                References and object   Pointers and references
                          references; no pointer  
                          arithmetic for ordinary 
                          references              

  Multiple inheritance    Class multiple          Can use virtual
  ambiguity               inheritance avoided;    inheritance for shared
                          interface default       virtual base classes
                          conflicts must be       
                          resolved                
  -----------------------------------------------------------------------

**Nuance:** Java references are not the same as C++ references. A Java
variable of a class type holds an object reference, and Java does not
expose pointer arithmetic.

------------------------------------------------------------------------

# 16. Interview traps and quick corrections

  -----------------------------------------------------------------------
  Incorrect / incomplete claim        Better answer
  ----------------------------------- -----------------------------------
  "Abstraction and encapsulation are  Abstraction exposes a useful
  the same."                          contract; encapsulation bundles and
                                      protects state.

  "Overloading is runtime             Overloading is selected at compile
  polymorphism."                      time; overriding enables runtime
                                      dispatch.

  "Java supports multiple             Java does not support multiple
  inheritance."                       inheritance of classes; it supports
                                      multiple interfaces.

  "Interfaces can have instance       Interface fields are implicitly
  fields."                            `public static final` constants.

  "An abstract class can be           No; it must be subclassed (directly
  instantiated."                      or indirectly) to create a concrete
                                      instance.

  "Static methods are overridden."    Static methods are hidden;
                                      selection is based on the
                                      compile-time type.

  "Java passes objects by reference." Java passes a copy of the object
                                      reference---everything is
                                      pass-by-value.

  "Every `finally` block is           It normally runs during
  guaranteed to run."                 control-flow exit, but abrupt
                                      process/JVM termination can prevent
                                      it.

  "A `LinkedList` always inserts in   Only the link operation is O(1)
  the middle in O(1)."                once the node is found; locating it
                                      is O(n).

  "`ConcurrentHashMap` is just a      It is a separate concurrent
  segmented `Hashtable`."             implementation; internal mechanics
                                      vary by Java version.

  "Composition always means a part    It models strong
  cannot exist outside the whole in   ownership/lifecycle responsibility
  reality."                           in the software design.

  "Singleton is always good."         It can create global state and
                                      hidden dependencies; use it only
                                      when the constraint is justified.

  "A shallow copy duplicates the      It copies the outer object while
  entire object graph."               sharing referenced objects.
  -----------------------------------------------------------------------

------------------------------------------------------------------------

# 17. Rapid-revision sheet

Use this section for a quick pass immediately before an interview.

## Definitions in one line

-   **OOP:** organize software around objects combining state and
    behaviour.
-   **Class:** a type/blueprint defining object structure and behaviour.
-   **Object:** an instance with identity and state.
-   **Encapsulation:** bundle state and behaviour; control access to
    preserve invariants.
-   **Abstraction:** expose essential operations while hiding
    implementation detail.
-   **Inheritance:** derive a more specialized type from a base type
    ("is-a").
-   **Polymorphism:** use a common contract with different
    implementations.
-   **Overloading:** same method name, different parameter lists;
    compile-time selection.
-   **Overriding:** subclass redefines an inherited instance method;
    runtime dispatch.
-   **Association:** objects are related or use one another.
-   **Aggregation:** weak whole--part relationship.
-   **Composition:** strong whole--part ownership relationship.
-   **Cohesion:** how focused a module's responsibilities are.
-   **Coupling:** how dependent modules are on each other.
-   **Dynamic dispatch:** runtime selection of an overridden method.

## Comparisons to memorize

  -----------------------------------------------------------------------
  Compare                             Recall
  ----------------------------------- -----------------------------------
  Abstraction vs encapsulation        Hide complexity vs protect state

  Overloading vs overriding           Different parameters / compile time
                                      vs same signature / runtime

  Abstract class vs interface         Shared state/implementation vs
                                      contract/capability

  Association vs aggregation vs       Related vs weak ownership vs strong
  composition                         ownership

  Shallow vs deep copy                Shared nested references vs copied
                                      nested objects

  `ArrayList` vs `LinkedList`         Resizable array vs doubly linked
                                      list

  `HashMap` vs `ConcurrentHashMap`    Not thread-safe vs concurrent map

  `StringBuilder` vs `StringBuffer`   Mutable, unsynchronized vs mutable,
                                      synchronized

  `throw` vs `throws`                 Throw now vs declare possible
                                      propagation

  `==` vs `equals()`                  Primitive value/reference identity
                                      comparison vs logical equality when
                                      implemented
  -----------------------------------------------------------------------

## If they ask X, reach for Y

  -----------------------------------------------------------------------
  Interview prompt                    Key point to say
  ----------------------------------- -----------------------------------
  Four pillars?                       Encapsulation, abstraction,
                                      inheritance, polymorphism.

  Most important difference?          Abstraction hides implementation
                                      complexity; encapsulation protects
                                      internal state.

  Same method name with different     Overloading; compile-time
  arguments?                          resolution.

  Child changes inherited method?     Overriding; runtime dispatch for
                                      instance methods.

  Shared code and state for related   Abstract class.
  classes?                            

  Capability across unrelated types?  Interface.

  Why no multiple class inheritance   Avoids ambiguity such as the
  in Java?                            diamond problem; interfaces provide
                                      multiple contracts.

  How is an overridden method         Dynamic dispatch based on the
  selected?                           actual object.

  Why override `equals()` and         Hash-based collections require
  `hashCode()` together?              equal objects to have equal hash
                                      codes.

  Need to build strings repeatedly?   `StringBuilder` in typical
                                      single-threaded code.

  Need a concurrent map?              Consider `ConcurrentHashMap`;
                                      remember it disallows null keys and
                                      values.

  How to close a file safely?         Try-with-resources.

  What makes good design?             High cohesion, low coupling, and
                                      appropriate SOLID principles.
  -----------------------------------------------------------------------

------------------------------------------------------------------------

# 18. Suggested interview study order

## Core --- learn and explain confidently

1.  OOP definition; class vs object.
2.  Four pillars, especially abstraction vs encapsulation.
3.  Overloading vs overriding.
4.  Abstract class vs interface.
5.  Inheritance types and diamond problem.
6.  Association, aggregation, composition.
7.  Constructors, `this`, `super`, static members, access modifiers.

## Java language --- practise examples

8.  Pass-by-value.
9.  `equals()` / `hashCode()` / `toString()`.
10. Shallow vs deep copy.
11. Exceptions and try-with-resources.
12. Collections and complexity.
13. String immutability and string pool.

## Design / deeper follow-ups

14. Dynamic dispatch and implementation concepts.
15. SOLID, cohesion, coupling.
16. Common design patterns.
17. Java vs C++ differences.

## Self-test checklist

-   [ ] Can I define OOP in 20 seconds?
-   [ ] Can I explain each pillar with a small example?
-   [ ] Can I distinguish abstraction from encapsulation without mixing
    them up?
-   [ ] Can I write a short overloading and overriding example?
-   [ ] Can I explain when to choose an abstract class versus an
    interface?
-   [ ] Can I explain the diamond problem and Java's approach?
-   [ ] Can I distinguish aggregation from composition without relying
    only on a memorized example?
-   [ ] Can I explain why Java is pass-by-value?
-   [ ] Can I explain the `equals()` / `hashCode()` contract?
-   [ ] Can I choose an appropriate collection and justify its
    complexity?
-   [ ] Can I explain checked vs unchecked exceptions and use
    try-with-resources?
-   [ ] Can I state SOLID and explain at least two principles with
    examples?

------------------------------------------------------------------------

## Final interview-answer formula

For most conceptual questions, answer in this order:

1.  **Definition:** one precise sentence.
2.  **Distinction:** compare it with the closest commonly confused
    concept.
3.  **Example:** give a tiny real-world or code example.
4.  **Trade-off / caveat:** mention when it is useful or where the
    simplified rule has limits.

Aim for a clear 20--40 second answer first. Add implementation details
only when the interviewer asks a follow-up.
