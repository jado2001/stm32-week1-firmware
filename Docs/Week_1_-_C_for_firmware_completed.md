# Week 1 — C for firmware

## Contents

- [Learn](#sec-learn)
  - [Pointers](#sec-pointers)
    - [Pointer arithmetic](#sec-pointer-arithmetic)
    - [Pointers and const](#sec-pointers-and-const)
    - [Returning pointers from functions](#sec-returning-pointers-from-functions)
    - [Pointer pitfalls](#sec-pointer-pitfalls)
  - [Arrays (and their relationship with pointers)](#sec-arrays-and-their-relationship-with-pointers)
    - [Firmware caveat: arrays decay to pointers](#sec-firmware-caveat-arrays-decay-to-pointers)
  - [Structs](#sec-structs)
    - [Basic struct definition and initialization](#sec-basic-struct-definition-and-initialization)
    - [Structs and pointers](#sec-structs-and-pointers)
    - [const with struct pointers](#sec-const-with-struct-pointers)
    - [Structs as representations of hardware](#sec-structs-as-representations-of-hardware)
      - [1. Imagine the peripheral’s registers in memory](#sec-1-imagine-the-peripherals-registers-in-memory)
      - [2. What does the struct accomplish?](#sec-2-what-does-the-struct-accomplish)
      - [3. What does the pointer do?](#sec-3-what-does-the-pointer-do)
      - [4. What happens when you write uart->CONTROL?](#sec-4-what-happens-when-you-write-uart-control)
      - [5. Why is volatile important?](#sec-5-why-is-volatile-important)
      - [6. One important real-world caveat](#sec-6-one-important-real-world-caveat)
    - [Struct padding and alignment](#sec-struct-padding-and-alignment)
      - [1. Alignment: why variables have preferred addresses](#sec-1-alignment-why-variables-have-preferred-addresses)
      - [2. Padding: why structs can be larger than expected](#sec-2-padding-why-structs-can-be-larger-than-expected)
      - [3. Member order can change the struct’s size](#sec-3-member-order-can-change-the-structs-size)
      - [4. Why this matters for memory-mapped hardware registers](#sec-4-why-this-matters-for-memory-mapped-hardware-registers)
      - [5. How to check padding in C](#sec-5-how-to-check-padding-in-c)
      - [6. Three situations to distinguish](#sec-6-three-situations-to-distinguish)
      - [Packed structs](#sec-packed-structs)
    - [Don’t assume structs are portable binary formats](#sec-dont-assume-structs-are-portable-binary-formats)
      - [1. The problem: a struct’s memory layout is implementation-dependent](#sec-1-the-problem-a-structs-memory-layout-is-implementation-dependent)
      - [2. Byte order: the same integer can have different bytes](#sec-2-byte-order-the-same-integer-can-have-different-bytes)
      - [3. The safer approach: define the binary format explicitly](#sec-3-the-safer-approach-define-the-binary-format-explicitly)
      - [4. When is sending a struct directly acceptable?](#sec-4-when-is-sending-a-struct-directly-acceptable)
      - [5. Packed structs, again](#sec-5-packed-structs-again)
      - [The firmware habit to develop](#sec-the-firmware-habit-to-develop)
    - [Bit fields](#sec-bit-fields)
      - [1. What is a bit field?](#sec-1-what-is-a-bit-field)
      - [2. Why are bit fields tempting in firmware?](#sec-2-why-are-bit-fields-tempting-in-firmware)
      - [3. Why you should not rely heavily on bit fields](#sec-3-why-you-should-not-rely-heavily-on-bit-fields)
      - [4. When are bit fields appropriate?](#sec-4-when-are-bit-fields-appropriate)
      - [5. The firmware habit worth developing](#sec-5-the-firmware-habit-worth-developing)
    - [Nested structs](#sec-nested-structs)
    - [Structs + enum: a common firmware pattern](#sec-structs-enum-a-common-firmware-pattern)
    - [Structs as the “object” in C](#sec-structs-as-the-object-in-c)
  - [Enums](#sec-enums)
    - [1. What an enum is and why firmware uses it](#sec-1-what-an-enum-is-and-why-firmware-uses-it)
    - [2. Use enums to implement state machines](#sec-2-use-enums-to-implement-state-machines)
    - [3. An enum is not safer than its underlying integer](#sec-3-an-enum-is-not-safer-than-its-underlying-integer)
    - [4. Explicitly assign values when the numbers matter](#sec-4-explicitly-assign-values-when-the-numbers-matter)
    - [5. Know the limitations: size, registers and bit masks](#sec-5-know-the-limitations-size-registers-and-bit-masks)
      - [A. The size of an enum is not generally fixed](#sec-a-the-size-of-an-enum-is-not-generally-fixed)
      - [B. Don’t use an enum as a substitute for a hardware register type](#sec-b-dont-use-an-enum-as-a-substitute-for-a-hardware-register-type)
      - [C. Enums are not bit flags](#sec-c-enums-are-not-bit-flags)
    - [6. Additional habits](#sec-6-additional-habits)
    - [What to remember about enums](#sec-what-to-remember-about-enums)
  - [Unions](#sec-unions)
    - [1. How a union works](#sec-1-how-a-union-works)
    - [2. Writing one member affects the others](#sec-2-writing-one-member-affects-the-others)
    - [3. The most useful firmware applications](#sec-3-the-most-useful-firmware-applications)
      - [A. Interpreting a value as bytes](#sec-a-interpreting-a-value-as-bytes)
      - [B. Representing mutually exclusive data (tagged union)](#sec-b-representing-mutually-exclusive-data-tagged-union)
      - [C. Saving RAM](#sec-c-saving-ram)
    - [4. What to be careful about](#sec-4-what-to-be-careful-about)
    - [5. What to remember about unions](#sec-5-what-to-remember-about-unions)
  - [Function pointers](#sec-function-pointers)
    - [1. What is a function pointer?](#sec-1-what-is-a-function-pointer)
    - [2. Function pointer types must match](#sec-2-function-pointer-types-must-match)
    - [3. Why function pointers are useful in firmware](#sec-3-why-function-pointers-are-useful-in-firmware)
      - [A. Callbacks: running code when an event occurs](#sec-a-callbacks-running-code-when-an-event-occurs)
      - [B. Hardware abstraction and interchangeable implementations](#sec-b-hardware-abstraction-and-interchangeable-implementations)
      - [C. State machines and operation tables](#sec-c-state-machines-and-operation-tables)
    - [4. typedef: making function pointers readable](#sec-4-typedef-making-function-pointers-readable)
    - [5. Firmware-specific pitfalls](#sec-5-firmware-specific-pitfalls)
  - [const](#sec-const)
    - [1. const variables: values that should not change](#sec-1-const-variables-values-that-should-not-change)
    - [2. const with pointers: the most important distinction](#sec-2-const-with-pointers-the-most-important-distinction)
    - [3. const in function parameters and return values](#sec-3-const-in-function-parameters-and-return-values)
    - [4. const and memory-mapped hardware registers](#sec-4-const-and-memory-mapped-hardware-registers)
    - [5. const and lookup tables](#sec-5-const-and-lookup-tables)
    - [6. const does not mean thread-safe or interrupt-safe](#sec-6-const-does-not-mean-thread-safe-or-interrupt-safe)
    - [7. Practical rules](#sec-7-practical-rules)
  - [static](#sec-static)
    - [1. static local variables: persistent state inside a function](#sec-1-static-local-variables-persistent-state-inside-a-function)
    - [2. static at file scope: internal linkage (module privacy)](#sec-2-static-at-file-scope-internal-linkage-module-privacy)
    - [3. Combining static with const and volatile](#sec-3-combining-static-with-const-and-volatile)
    - [4. static inline in headers](#sec-4-static-inline-in-headers)
    - [Quick reference](#sec-quick-reference)
  - [volatile](#sec-volatile)
    - [1. What volatile does](#sec-1-what-volatile-does)
    - [2. Case A: memory-mapped hardware registers](#sec-2-case-a-memory-mapped-hardware-registers)
    - [3. Case B: variables shared between an ISR and the main code](#sec-3-case-b-variables-shared-between-an-isr-and-the-main-code)
    - [4. What volatile does NOT do](#sec-4-what-volatile-does-not-do)
    - [5. Where the volatile goes in a pointer declaration](#sec-5-where-the-volatile-goes-in-a-pointer-declaration)
    - [6. Don’t overuse it](#sec-6-dont-overuse-it)
    - [7. Decision table](#sec-7-decision-table)
  - [Bit manipulation](#sec-bit-manipulation)
    - [1. The operators](#sec-1-the-operators)
    - [2. Set, clear, toggle and test a single bit](#sec-2-set-clear-toggle-and-test-a-single-bit)
    - [3. Multi-bit fields: mask, shift, clear, then set](#sec-3-multi-bit-fields-mask-shift-clear-then-set)
      - [What is a mask?](#sec-what-is-a-mask)
    - [4. Patterns you will use on real hardware](#sec-4-patterns-you-will-use-on-real-hardware)
      - [ODR vs BSRR (STM32 GPIO)](#sec-odr-vs-bsrr-stm32-gpio)
    - [5. Common pitfalls](#sec-5-common-pitfalls)
      - [Pitfalls explained](#sec-pitfalls-explained)
    - [6. Handy idioms](#sec-6-handy-idioms)
  - [Integer widths, signedness, overflow and implicit conversions](#sec-integer-widths-signedness-overflow-and-implicit-conversions)
    - [1. Use fixed-width types](#sec-1-use-fixed-width-types)
    - [2. Signedness and overflow](#sec-2-signedness-and-overflow)
    - [3. Integer promotion and the usual arithmetic conversions](#sec-3-integer-promotion-and-the-usual-arithmetic-conversions)
    - [4. The signed/unsigned comparison trap](#sec-4-the-signed-unsigned-comparison-trap)
    - [5. Narrowing and truncation](#sec-5-narrowing-and-truncation)
    - [6. Literals and suffixes](#sec-6-literals-and-suffixes)
    - [7. Detect overflow before it happens](#sec-7-detect-overflow-before-it-happens)
    - [8. Let the compiler help](#sec-8-let-the-compiler-help)
  - [Memory layout: stack, static/global storage, heap, code/flash](#sec-memory-layout-stack-static-global-storage-heap-code-flash)
    - [1. The big picture](#sec-1-the-big-picture)
    - [2. Linker sections](#sec-2-linker-sections)
      - [What a linker script does](#sec-what-a-linker-script-does)
    - [3. Where does each variable go?](#sec-3-where-does-each-variable-go)
    - [4. What happens before main() runs](#sec-4-what-happens-before-main-runs)
    - [5. The stack](#sec-5-the-stack)
    - [6. The heap](#sec-6-the-heap)
    - [7. Code and flash](#sec-7-code-and-flash)
    - [8. How to inspect memory usage](#sec-8-how-to-inspect-memory-usage)
- [Build / Practice](#sec-build-practice)
  - [1. Bit-manipulation helpers](#sec-1-bit-manipulation-helpers)
  - [2. Register-style GPIO abstraction (on the board)](#sec-2-register-style-gpio-abstraction-on-the-board)
  - [3. UART ring buffer (on the board)](#sec-3-uart-ring-buffer-on-the-board)
  - [4. Warnings-clean build](#sec-4-warnings-clean-build)
- [Build / Practice: New Concepts](#sec-build-practice-new-concepts)
  - [Board support package (BSP) and BSP drivers](#sec-board-support-package-bsp-and-bsp-drivers)
    - [What a BSP is](#sec-what-a-bsp-is)
    - [BSP drivers](#sec-bsp-drivers)
    - [Where it sits in the software stack](#sec-where-it-sits-in-the-software-stack)
    - [Why it matters](#sec-why-it-matters)
    - [Relation to the GPIO task](#sec-relation-to-the-gpio-task)
  - [GPIO ports and pins](#sec-gpio-ports-and-pins)
    - [What it is](#sec-what-it-is)
    - [Where you met it](#sec-where-you-met-it)
    - [Why it matters](#sec-why-it-matters-2)
    - [Making a port pointer visible to other files](#sec-making-a-port-pointer-visible-to-other-files)
      - [Way 1: extern declaration in the header, definition in the .c](#sec-way-1-extern-declaration-in-the-header-definition-in-the-c)
      - [Way 2: a macro in the header](#sec-way-2-a-macro-in-the-header)
      - [Side by side](#sec-side-by-side)
      - [A third way you’ll see, and why it’s weaker](#sec-a-third-way-youll-see-and-why-its-weaker)
  - [RCC (reset and clock control)](#sec-rcc-reset-and-clock-control)
    - [What it is](#sec-what-it-is-2)
    - [Where you met it](#sec-where-you-met-it-2)
    - [Why it matters](#sec-why-it-matters-3)
    - [The clock experiment (task 2)](#sec-the-clock-experiment-task-2)
  - [Register reset values](#sec-register-reset-values)
    - [What it is](#sec-what-it-is-3)
    - [Where you met it](#sec-where-you-met-it-3)
    - [Why it matters](#sec-why-it-matters-4)
  - [Button bounce and the loop period](#sec-button-bounce-and-the-loop-period)
    - [What it is](#sec-what-it-is-4)
    - [Where you met it](#sec-where-you-met-it-4)
    - [Choosing the loop period](#sec-choosing-the-loop-period)
  - [My notes](#sec-my-notes)
      - [Creating a pair of files](#sec-creating-a-pair-of-files)
      - [Unit-testing a module in the Keil simulator](#sec-unit-testing-a-module-in-the-keil-simulator)
      - [Debugging in Keil: things to remember](#sec-debugging-in-keil-things-to-remember)
      - [The System Viewer](#sec-the-system-viewer)
- [Debug / Think like an engineer](#sec-debug-think-like-an-engineer)
- [Done when](#sec-done-when)


**Focus:** Turn existing C knowledge into firmware-oriented habits.

## <a id="sec-learn"></a>Learn

Topics covered in this section:

- Pointers, arrays, structs, enums, unions, function pointers, `const`, `static` and `volatile`.
- Bit manipulation: masks, shifts, set/clear/toggle/test operations.
- Integer widths (`uint8_t`, `uint16_t`, `uint32_t`), signedness, overflow and implicit conversions.
- Memory layout at a practical level: stack, static/global storage, heap, code/flash.
- Why `volatile` matters for memory-mapped registers and variables shared with interrupts, and why `volatile` is not a synchronization mechanism.

### <a id="sec-pointers"></a>Pointers

- A pointer is a variable.
- The value of a pointer variable is an address.
- Always initialize pointers: `uint8_t *p = NULL;` (or point them at a valid object right away).
- You can find the address of the pointer itself using the address-of operator `&`. Example: `&p`
- Dereferencing a pointer = accessing the data it points to using `*`. Example: `*p`
- You can allocate and release storage on the heap with `malloc()` and `free()` (from `<stdlib.h>`). `new` and `delete` are C++ keywords and do not exist in C. Many firmware projects avoid the heap entirely (see Memory layout).
- Pointers and the dereference operator let you achieve pass-by-reference.

#### <a id="sec-pointer-arithmetic"></a>Pointer arithmetic

- `ptr++` : moves the pointer to the next array element.
- `ptr--` : moves the pointer to the previous array element.
- `ptr + n` : advances the pointer by `n * sizeof(type)` bytes.
- `ptr - n` : moves the pointer back by `n * sizeof(type)` bytes.
- Subtracting two pointers to the same array gives the number of elements between them: `ptrdiff_t n = ptr2 - ptr1;`
- You can compare two pointers with `==` and `!=` to check whether they point to the same location.

#### <a id="sec-pointers-and-const"></a>Pointers and const

There are three variations. Read the declaration from right to left.

- **Pointer to constant** (`const int *`): the data cannot be changed through the pointer, but the pointer can point somewhere else.
- **Constant pointer** (`int * const`): the data can be changed, but the pointer cannot point somewhere else.
- **Constant pointer to constant** (`const int * const`): neither the data nor the pointer can change.

```c
int high_score = 100;
int low_score  = 65;
 
const int *score_ptr1 = &high_score;
*score_ptr1 = 86;            /* ERROR: data is const   */
score_ptr1  = &low_score;    /* OK                     */
 
int * const score_ptr2 = &high_score;
*score_ptr2 = 86;            /* OK                     */
score_ptr2  = &low_score;    /* ERROR: pointer is const */
 
const int * const score_ptr3 = &high_score;
*score_ptr3 = 86;            /* ERROR                  */
score_ptr3  = &low_score;    /* ERROR                  */
```

#### <a id="sec-returning-pointers-from-functions"></a>Returning pointers from functions

- A function can return a pointer to memory it allocated dynamically, or to data that was passed in.
- **Never return a pointer to a local (stack) variable.** The variable ceases to exist when the function returns.

#### <a id="sec-pointer-pitfalls"></a>Pointer pitfalls

- Uninitialized pointers.
- Dangling pointers: pointers to released memory or to memory that is no longer valid.
- Leaking memory: forgetting to release allocated memory.

### <a id="sec-arrays-and-their-relationship-with-pointers"></a>Arrays (and their relationship with pointers)

- The value of an array name is the address of its first element. Dereferencing the array name yields the value of the first element.
- You can access array/pointer data in several equivalent ways:
    - Subscript notation: `array_name[index]`, `pointer_name[index]`
    - Offset notation: `*(array_name + index)`, `*(pointer_name + index)`

```
array_name[idx] == pointer_name[idx] == *(array_name + idx) == *(pointer_name + idx)
```

#### <a id="sec-firmware-caveat-arrays-decay-to-pointers"></a>Firmware caveat: arrays decay to pointers

When an array is passed to a function, the function receives only a pointer to the first element. The length is lost, and `sizeof` inside the function gives the size of the pointer, not of the array. In firmware, always pass the length alongside the pointer.

```c
uint16_t samples[8];
 
void process(const uint16_t *buf, size_t len)
{
    /* sizeof(buf) is the size of a pointer (4 bytes on Cortex-M), NOT 16 */
    for (size_t i = 0; i < len; i++) { /* ... buf[i] ... */ }
}
 
process(samples, sizeof(samples) / sizeof(samples[0]));   /* 8 elements */
```

### <a id="sec-structs"></a>Structs

#### <a id="sec-basic-struct-definition-and-initialization"></a>Basic struct definition and initialization

```c
struct Point {
    int x;
    int y;
};
struct Point p = {10, 20};
```

Access members with the dot operator. Example: `p.x`

**typedef struct.** The `typedef` keyword creates an alias for an existing type. It makes type names shorter and easier to read, and it expresses intent better. In modern C, `typedef` is often used together with `struct`, `enum` and function pointers to keep code clean. Using it is a style choice: your code works the same without it.

With `typedef`, you avoid writing `struct` every time you declare an instance:

```c
typedef struct {
    int x;
    int y;
} Point;
Point p = {10, 20};
```

#### <a id="sec-structs-and-pointers"></a>Structs and pointers

Pointers make code more efficient, especially when passing structs to functions or changing their values. Access members through a pointer with the arrow operator:

```c
Point *ptr = &p;
ptr->x = 5;          /* same as (*ptr).x = 5; */
```

Using pointers with structs is helpful when:

- You want to avoid copying large amounts of data (faster, uses less memory).
- You want to change values inside a function.
- You want to create structs dynamically with `malloc()` while the program is running.

#### <a id="sec-const-with-struct-pointers"></a>const with struct pointers

This is an important firmware habit:

```c
void process_packet(const Packet *packet)
{
    /* read packet */
}
```

It communicates: "This function needs access to the packet, but isn’t allowed to modify it." You will see this throughout drivers and HALs. (The three `const` pointer variations are described under Pointers and const, and again in the Const section.)

#### <a id="sec-structs-as-representations-of-hardware"></a>Structs as representations of hardware

A `struct` lets you give meaningful names to specific memory addresses, so you can access hardware registers using ordinary C syntax.

##### <a id="sec-1-imagine-the-peripherals-registers-in-memory"></a>1. Imagine the peripheral’s registers in memory

Suppose a microcontroller has a UART peripheral with three 32-bit registers: `CONTROL` configures the peripheral, `STATUS` reports its current state, and `DATA` holds data being transmitted or received. Assume the hardware manual specifies these addresses:

| Address | Register | Purpose |
|---|---|---|
| `0x40000000` | `CONTROL` | 4 bytes · Configuration |
| `0x40000004` | `STATUS` | 4 bytes · Peripheral state |
| `0x40000008` | `DATA` | 4 bytes · Transmitted/received data |

Each register begins four bytes after the previous one. The addresses aren’t arbitrary locations in ordinary RAM: they belong to a region of the processor’s address space assigned to peripherals. The hardware designer has defined what each register does. Your C program needs a convenient way to access them.

##### <a id="sec-2-what-does-the-struct-accomplish"></a>2. What does the struct accomplish?

```c
typedef struct {
    volatile uint32_t CONTROL;
    volatile uint32_t STATUS;
    volatile uint32_t DATA;
} UART_Registers;
```

A `struct` groups several members into one type. Here it groups three 32-bit integers. Each member has an offset relative to the beginning of the structure:

| Member | Offset | Address if the structure starts at `0x40000000` |
|---|---|---|
| `CONTROL` | 0 | `0x40000000` |
| `STATUS` | 4 | `0x40000004` |
| `DATA` | 8 | `0x40000008` |

This assumes each member is 4 bytes and the compiler inserts no padding, so the total size is 12 bytes. The compiler calculates the offsets at compile time; you don’t need to compute each address by hand.

##### <a id="sec-3-what-does-the-pointer-do"></a>3. What does the pointer do?

```c
UART_Registers *uart = (UART_Registers *)0x40000000;
```

This is the part that connects the C structure to the hardware. Read it from the inside out:

- `(UART_Registers *)0x40000000` casts the numerical address to a pointer of type `UART_Registers *`. You are telling the compiler: treat this address as the beginning of a `UART_Registers` object.
- `UART_Registers *uart = ...;` declares a pointer named `uart` that holds that address. It does not allocate a new structure or copy the registers into RAM.

The structure type tells the compiler how the members are arranged relative to the address stored in the pointer.

##### <a id="sec-4-what-happens-when-you-write-uart-control"></a>4. What happens when you write uart->CONTROL?

```c
uart->CONTROL = 0x01;        /* equivalent to (*uart).CONTROL = 0x01; */
uint32_t status = uart->STATUS;
```

- `uart` contains the address `0x40000000`.
- The compiler knows `CONTROL` is at offset 0, so the program writes `0x01` to the register at `0x40000000`.
- Likewise, `STATUS` is four bytes into the structure, so the program reads the 32-bit value at `0x40000004`.

You could access the addresses manually with pointer arithmetic, but the structure makes the code easier to read and maintain.

##### <a id="sec-5-why-is-volatile-important"></a>5. Why is volatile important?

Each member is declared `volatile uint32_t`. The `volatile` qualifier tells the compiler that accesses to the object are observable and must not be optimized away or treated as ordinary values that cannot change unexpectedly. Hardware can change register values independently of your code (for example, a UART status register changes when a byte finishes transmitting).

However, `volatile` does not make an operation atomic, does not synchronize multiple threads, and does not guarantee that a read-modify-write sequence is safe. See the dedicated Volatile section below.

**TL;DR** Ordinary variable: the program controls when it changes. Volatile variable: something outside normal program flow may change it.

##### <a id="sec-6-one-important-real-world-caveat"></a>6. One important real-world caveat

The example assumes 32-bit registers at offsets 0, 4 and 8. Real peripherals do not necessarily follow this: some registers are 8 or 16 bits wide, some have gaps between them, and some have special read/write behavior. For real firmware, ensure that:

- The member offsets match the hardware reference manual.
- The member widths and access rules match the registers.
- The compiler’s structure layout matches the required memory map.
- The pointer uses the correct peripheral base address.

This is why embedded libraries (CMSIS device headers, vendor HALs) provide predefined register structures and base-address definitions instead of asking you to invent them.

**Central idea:** `struct` describes the arrangement of related fields in memory; pointers identify where an object is located; `volatile` supports correct access to values that can change outside normal program flow. Combined, they let you describe a peripheral’s register layout and use it through familiar member-access syntax.

#### <a id="sec-struct-padding-and-alignment"></a>Struct padding and alignment

You don’t need to memorize every detail of padding and alignment. You need to understand how they affect memory layout, hardware registers and communication protocols.

##### <a id="sec-1-alignment-why-variables-have-preferred-addresses"></a>1. Alignment: why variables have preferred addresses

Alignment means a variable is stored at an address that satisfies the alignment requirement of its type. For example, on a typical 32-bit system a `char` needs 1-byte alignment, a `uint16_t` needs 2-byte alignment and a `uint32_t` needs 4-byte alignment (illustrative; actual requirements depend on the target and compiler). A 4-byte-aligned `uint32_t` starts at an address divisible by 4: `0x1000`, `0x1004`, `0x1008`, and so on. `0x1001`, `0x1002` and `0x1003` are misaligned.

- Some processors access aligned data more efficiently.
- Some architectures or instructions restrict unaligned access.
- Misaligned accesses can cause faults on certain processors or configurations.

**Firmware habit:** The target processor determines which alignments are required, supported or efficient. Never assume all processors behave identically.

##### <a id="sec-2-padding-why-structs-can-be-larger-than-expected"></a>2. Padding: why structs can be larger than expected

Padding is unused space the compiler inserts between members, or at the end of a struct, to satisfy alignment requirements.

```c
#include <stdint.h>
 
struct Example {
    uint8_t  a;
    uint32_t b;
    uint16_t c;
};
```

Assuming `uint8_t` has size/alignment 1, `uint16_t` has 2 and `uint32_t` has 4, the compiler might lay it out like this:

| Member | Offset | Size |
|---|---|---|
| `a` | 0 | 1 byte |
| Padding | 1–3 | 3 bytes |
| `b` | 4 | 4 bytes |
| `c` | 8 | 2 bytes |
| Trailing padding | 10–11 | 2 bytes |

The total size is 12 bytes (7 bytes of data + 5 bytes of padding), not 7. Trailing padding makes the struct’s size a multiple of its alignment so that every element of an array of these structs keeps its members aligned (12 is divisible by 4, so each element’s `b` stays 4-byte aligned, assuming the array itself is aligned).

##### <a id="sec-3-member-order-can-change-the-structs-size"></a>3. Member order can change the struct’s size

```c
struct A { uint8_t a; uint32_t b; uint16_t c; };   /* 12 bytes */
struct B { uint32_t b; uint16_t c; uint8_t a; };   /*  8 bytes */
```

| Struct | Data bytes | Padding bytes | Total |
|---|---|---|---|
| `struct A` | 7 | 5 | 12 |
| `struct B` | 7 | 1 | 8 |

Putting the largest members first reduces padding. This can matter with limited SRAM, large arrays or memory-sensitive data structures. However, **don’t reorder members casually** when a struct represents a hardware register map or an external data format: there, the layout is part of the required interface.

##### <a id="sec-4-why-this-matters-for-memory-mapped-hardware-registers"></a>4. Why this matters for memory-mapped hardware registers

Consider the earlier register map (`CONTROL` at `0x40000000`, `STATUS` at `0x40000004`, `DATA` at `0x40000008`) and this modified definition:

```c
typedef struct {
    uint8_t  CONTROL;
    uint32_t STATUS;
    uint32_t DATA;
} UART_Registers;
```

The compiler might insert 3 bytes of padding before `STATUS`, placing it at offset 4. That happens to preserve the expected address here, but never rely on intuition alone to determine register offsets. In more complicated layouts, unexpected member sizes, padding or compiler-specific rules could place a register at the wrong address.

For hardware register maps, check the reference manual and the vendor’s definitions. Use fixed-width types such as `uint32_t` as required by the register specification, and use `volatile` appropriately. `volatile` does not eliminate padding or guarantee atomic access.

##### <a id="sec-5-how-to-check-padding-in-c"></a>5. How to check padding in C

```c
#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
 
struct Example { uint8_t a; uint32_t b; uint16_t c; };
 
int main(void)
{
    printf("Size: %zu\n", sizeof(struct Example));
    printf("a offset: %zu\n", offsetof(struct Example, a));
    printf("b offset: %zu\n", offsetof(struct Example, b));
    printf("c offset: %zu\n", offsetof(struct Example, c));
    return 0;
}
```

`sizeof` gives the total size including padding; `offsetof` gives where a member begins. For the illustrative layout you would expect Size 12, a offset 0, b offset 4, c offset 8. These results are illustrative, not universal: compile and run with the toolchain and target settings you actually use. For register maps, you can also verify layout at compile time with `_Static_assert(offsetof(UART_Registers, STATUS) == 4, "STATUS offset");`.

##### <a id="sec-6-three-situations-to-distinguish"></a>6. Three situations to distinguish

- **Ordinary application data:** padding is generally fine. Reorder members when it reduces RAM usage and measure with `sizeof`.
- **Hardware register maps:** offsets must match the documented register offsets exactly. Use vendor definitions, or verify your own with `offsetof` and compile-time checks.
- **Communication protocols and binary formats:** don’t assume a struct’s in-memory representation matches the bytes expected by UART, CAN, SPI or a file format. Serialize and deserialize fields explicitly.

##### <a id="sec-packed-structs"></a>Packed structs

Some compilers support attributes or pragmas that reduce or eliminate padding:

```c
struct __attribute__((packed)) Packet {
    uint8_t  type;
    uint32_t value;
};
```

This is compiler-specific, not standard C. It can make a binary layout match a specified format, but it can also create unaligned members and potentially slower or unsafe accesses. Don’t use packed structs as a universal fix, and don’t assume they are appropriate for memory-mapped registers.

#### <a id="sec-dont-assume-structs-are-portable-binary-formats"></a>Don’t assume structs are portable binary formats

**Principle:** A C struct describes how data is organized in your program’s memory. It does not automatically define how that data is represented as bytes outside your program.

##### <a id="sec-1-the-problem-a-structs-memory-layout-is-implementation-dependent"></a>1. The problem: a struct’s memory layout is implementation-dependent

```c
typedef struct {
    uint8_t  id;
    uint32_t value;
    uint16_t checksum;
} SensorData;
 
SensorData data = {1, 1000, 42};
send_uart((uint8_t *)&data, sizeof(data));   /* sends raw bytes, padding included */
```

Only 7 bytes are meaningful, but `sizeof(data)` might be 12. Three problems:

- **Padding:** extra, undefined bytes may be transmitted.
- **Byte order:** the representation of `value = 1000` could differ between systems.
- **Layout:** different compilers, targets or build settings may produce different offsets or sizes.

The receiver might expect 7 bytes and get 12, or interpret the bytes incorrectly. Even if both devices use the same compiler today, nothing guarantees their binary representations will always match.

##### <a id="sec-2-byte-order-the-same-integer-can-have-different-bytes"></a>2. Byte order: the same integer can have different bytes

The 32-bit integer 1000 is `0x000003E8`. On a little-endian system its bytes in memory are `E8 03 00 00`; on a big-endian system they are `00 00 03 E8`. Both represent the same integer; only the storage order differs. Many modern microcontrollers, including common STM32 targets, are little-endian, but your protocol must define its byte order independently of that fact.

##### <a id="sec-3-the-safer-approach-define-the-binary-format-explicitly"></a>3. The safer approach: define the binary format explicitly

Construct the message byte by byte. Example protocol:

| Byte offset | Meaning | Encoding |
|---|---|---|
| 0 | Sensor ID | 1 byte |
| 1–4 | Sensor value | 32-bit little-endian |
| 5–6 | Checksum | 16-bit little-endian |

```c
void encode_sensor_data(uint8_t *buffer, uint8_t id,
                        uint32_t value, uint16_t checksum)
{
    buffer[0] = id;
    buffer[1] = (uint8_t)(value);          /* lowest 8 bits: 0xE8 for 1000 */
    buffer[2] = (uint8_t)(value >> 8);     /* 0x03 */
    buffer[3] = (uint8_t)(value >> 16);    /* 0x00 */
    buffer[4] = (uint8_t)(value >> 24);    /* 0x00 */
    buffer[5] = (uint8_t)(checksum);
    buffer[6] = (uint8_t)(checksum >> 8);
}
 
uint8_t packet[7];
encode_sensor_data(packet, 1, 1000, 42);
send_uart(packet, sizeof(packet));
```

Why the casts work: converting an integer to `uint8_t` is defined in C as reduction modulo 256, which is equivalent to keeping the lowest 8 bits. Shifting right first moves the byte you want into the lowest 8 bits. The packet is now exactly 7 bytes regardless of padding in `SensorData`, and any receiver implementing the same protocol can rebuild the values. A real protocol may also need framing, length fields, validation and error handling.

##### <a id="sec-4-when-is-sending-a-struct-directly-acceptable"></a>4. When is sending a struct directly acceptable?

It isn’t universally forbidden. The key is whether the binary layout is deliberately controlled and verified.

| Situation | Raw struct transmission? |
|---|---|
| UART message between independently developed devices | Avoid; serialize explicitly |
| CAN application data | Define the signal layout and encode fields explicitly |
| SPI communication with a sensor | Follow the device’s specified byte format |
| Data shared between tasks in one firmware application | Usually fine |
| Data shared between firmware modules built with the same verified ABI | Can be appropriate |
| Binary file or flash data that must survive firmware updates | Use an explicitly defined, versioned format |
| Two systems deliberately sharing a verified ABI and struct layout | Possible, with documented constraints |

Even on the same microcontroller, writing a struct to flash and reading it back later can be risky: a new firmware version might change the struct definition, compiler settings or representation. Persistent data should have a defined format and often a version field.

##### <a id="sec-5-packed-structs-again"></a>5. Packed structs, again

`__attribute__((packed))` can eliminate padding, but it doesn’t standardize byte order, doesn’t handle versioning or validation, can create unaligned accesses, and depends on the compiler. It can be useful when the representation is explicitly specified and the target/compiler behavior is understood; it is not, by itself, a portable serialization format.

##### <a id="sec-the-firmware-habit-to-develop"></a>The firmware habit to develop

Whenever you see `send_uart((uint8_t *)&data, sizeof(data));`, ask yourself:

- Does the protocol specify the exact byte layout?
- Could the struct contain padding?
- Is the byte order explicitly defined?
- Could the sender and receiver use different compilers or architectures?
- Will this data need to remain compatible across firmware versions?

If you cannot confidently answer those questions, explicitly serialize the fields.

**Remember:** Structs organize data in memory; protocols define data on the wire. Your firmware must deliberately connect the two.

#### <a id="sec-bit-fields"></a>Bit fields

Bit fields let you represent individual bits or groups of bits as named members of a struct, but their memory layout is implementation-defined. That makes them convenient in some situations and risky when you need precise control over hardware registers or binary data.

##### <a id="sec-1-what-is-a-bit-field"></a>1. What is a bit field?

```c
struct Status {
    unsigned int ready : 1;   /* 1 bit:  0 or 1 */
    unsigned int error : 1;   /* 1 bit:  0 or 1 */
    unsigned int mode  : 2;   /* 2 bits: 0 to 3 */
};
 
struct Status status = {0};
status.ready = 1;
status.mode  = 2;
if (status.ready) { /* device is ready */ }
```

The widths specify the bits available for each member, not a guaranteed total size. The compiler may allocate fields in a storage unit and add padding.

##### <a id="sec-2-why-are-bit-fields-tempting-in-firmware"></a>2. Why are bit fields tempting in firmware?

Registers often use individual bits to control hardware functions, so a bit-field struct (`enable : 1`, `irq : 1`, `mode : 2`) looks like a natural model. The problem is that C does not guarantee that these fields occupy the exact bit positions the hardware requires. Allocation order, storage unit and alignment depend on the compiler and target, so a struct that looks correct may not match the real register layout.

##### <a id="sec-3-why-you-should-not-rely-heavily-on-bit-fields"></a>3. Why you should not rely heavily on bit fields

- **A. You cannot portably guarantee their layout.** You might expect `enable` in bit 0, `irq` in bit 1 and `mode` in bits 2–3, but C doesn’t guarantee that order. If you need to set bit 0 of a register, you must know the operation truly targets bit 0.
- **B. A field assignment may generate unexpected hardware accesses.** `registers->enable = 1;` looks like a one-bit write, but the compiler may implement it as a read-modify-write of the whole storage unit. That is dangerous for write-one-to-clear (W1C) flags, read-to-clear flags, write-only registers, and registers that hardware updates asynchronously (a read-modify-write can overwrite a change that occurred between the read and the write).
- **C. Behavior varies between compilers and targets.** Layout and some access details are implementation-defined, so code that works on one toolchain may not work on another.
- **D. They offer less control than explicit bit manipulation.** With masks and shifts the intended bit positions are visible in the code (see the Bit manipulation section).

```c
#define CTRL_ENABLE_MASK (1u << 0)
#define CTRL_REG (*(volatile uint32_t *)0x40000000u)
 
CTRL_REG |= CTRL_ENABLE_MASK;
```

This illustrates the explicit approach but is not a universal recipe: the address, register width and permitted operation must match the MCU’s reference manual, and even a mask-based read-modify-write is unsafe for some registers.

##### <a id="sec-4-when-are-bit-fields-appropriate"></a>4. When are bit fields appropriate?

| Use case | Recommendation |
|---|---|
| Memory-mapped hardware registers | Prefer masks and shifts, or the vendor’s register-access definitions |
| Protocol packets and binary file formats | Prefer explicit encoding and decoding with masks and shifts |
| Ordinary application data | Reasonable when compiler-specific layout is not important |
| Compact flags or small internal representations | Consider them if layout and performance are acceptable for your target |

Also: you cannot take the address of a bit-field member, and bit fields are restricted in the types they may use.

##### <a id="sec-5-the-firmware-habit-worth-developing"></a>5. The firmware habit worth developing

When you meet a register definition in a datasheet, ask:

- Which exact bit positions represent the fields?
- What happens when I read or write this register? Is there special behavior such as write-one-to-clear?
- What memory accesses will my C code generate? For critical cases, inspect the compiler output or disassembly.

**Bottom line:** Know how to read bit fields because you will meet them in existing C code, but prioritize masks, shifts, register access semantics and the reference manual.

#### <a id="sec-nested-structs"></a>Nested structs

```c
typedef struct {
    uint32_t baudrate;
    uint8_t  data_bits;
} UART_Config;
 
typedef struct {
    UART_Config config;
    uint8_t     enabled;
} UART;
 
UART uart;
uart.config.baudrate  = 115200;
uart.config.data_bits = 8;
```

This is useful when modeling larger peripherals or driver state.

#### <a id="sec-structs-enum-a-common-firmware-pattern"></a>Structs + enum: a common firmware pattern

```c
typedef enum {
    SENSOR_IDLE,
    SENSOR_RUNNING,
    SENSOR_ERROR
} SensorState;
 
typedef struct {
    SensorState state;
    uint32_t    sample_count;
    uint16_t    last_value;
} Sensor;
 
Sensor sensor;
sensor.state = SENSOR_RUNNING;
sensor.sample_count++;
```

This is a natural way to represent driver state machines.

#### <a id="sec-structs-as-the-object-in-c"></a>Structs as the “object” in C

C doesn’t have classes, but you can create something that behaves somewhat like an object: a struct holds the state, and functions operate on it.

```c
typedef struct {
    uint32_t baudrate;
    uint8_t  enabled;
} UART;
 
void UART_Init(UART *uart);
void UART_Enable(UART *uart);
void UART_Disable(UART *uart);
 
UART uart;
UART_Init(&uart);
UART_Enable(&uart);
```

**Mental model:** struct = state/data; functions = operations on that state. You’ll see variations of this pattern everywhere in embedded software.

### <a id="sec-enums"></a>Enums

Enums are simple, but they help you write code that represents hardware states, operating modes and control logic clearly.

#### <a id="sec-1-what-an-enum-is-and-why-firmware-uses-it"></a>1. What an enum is and why firmware uses it

An enum (enumeration) defines a set of named integer constants.

```c
typedef enum {
    MOTOR_STOPPED,    /* 0 */
    MOTOR_STARTING,   /* 1 */
    MOTOR_RUNNING,    /* 2 */
    MOTOR_FAULT       /* 3 */
} MotorState;
 
MotorState motor_state = MOTOR_STOPPED;
motor_state = MOTOR_RUNNING;
 
if (motor_state == MOTOR_FAULT) { /* handle the fault */ }
```

By default, values are assigned sequentially starting at 0. The main benefit is expressing intent: `if (motor_state == MOTOR_FAULT)` is far easier to understand and maintain than `if (motor_state == 3)`. In firmware you will frequently use enums for:

- State machines: `IDLE`, `INITIALIZING`, `ACTIVE`, `ERROR`.
- Communication states: `UART_READY`, `UART_BUSY`, `UART_ERROR`.
- Operating modes: `NORMAL_MODE`, `DIAGNOSTIC_MODE`.
- Function return statuses and error categories.

#### <a id="sec-2-use-enums-to-implement-state-machines"></a>2. Use enums to implement state machines

This is probably the most important practical use of enums in firmware. Imagine an STM32-based controller that starts a motor, monitors it and handles faults:

```c
typedef enum { MOTOR_IDLE, MOTOR_STARTING, MOTOR_RUNNING, MOTOR_ERROR } MotorState;
 
void update_motor(MotorState *state, int start_requested, int fault_detected)
{
    switch (*state)
    {
        case MOTOR_IDLE:
            if (start_requested) { *state = MOTOR_STARTING; }
            break;
        case MOTOR_STARTING:
            /* wait for startup to complete */
            *state = MOTOR_RUNNING;
            break;
        case MOTOR_RUNNING:
            if (fault_detected) { *state = MOTOR_ERROR; }
            break;
        case MOTOR_ERROR:
            /* keep the motor disabled */
            break;
        default:
            /* unexpected state */
            *state = MOTOR_ERROR;
            break;
    }
}
```

This simplifies the real startup process but illustrates the structure: the enum defines the possible states, and the `switch` defines the behavior in each state.

**Firmware habit:** When a device has distinct operating states, represent them with an enum instead of a collection of unrelated integers and Boolean flags. Transitions become easier to read, test and debug.

#### <a id="sec-3-an-enum-is-not-safer-than-its-underlying-integer"></a>3. An enum is not safer than its underlying integer

An enum gives names to integer values. It does not create a special runtime representation with extra safety guarantees. In C, an enum variable can hold a value that matches no named enumerator, for example through a cast or invalid external input:

```c
typedef enum { MODE_OFF = 0, MODE_ON = 1 } DeviceMode;
DeviceMode mode = (DeviceMode)42;    /* the compiler generally won't stop this */
```

Values may originate from UART/CAN messages, EEPROM or flash-stored configuration, sensors and peripherals, or memory corruption. **Habit: validate values from external sources before treating them as valid states.**

```c
if (received_mode <= MODE_ON) {
    mode = (DeviceMode)received_mode;
} else {
    /* reject invalid mode */
}
```

This range check works because the valid values are contiguous from zero. For enums with gaps or negative values, check each permitted value explicitly (for example with a `switch`).

#### <a id="sec-4-explicitly-assign-values-when-the-numbers-matter"></a>4. Explicitly assign values when the numbers matter

```c
typedef enum {
    COMM_OK        = 0,
    COMM_TIMEOUT   = 1,
    COMM_CHECKSUM  = 2,
    COMM_NOT_READY = 3
} CommStatus;
 
typedef enum {            /* values defined by a CAN message specification */
    CAN_MODE_OFF     = 0x00,
    CAN_MODE_NORMAL  = 0x10,
    CAN_MODE_SERVICE = 0x20
} CanMode;
```

Explicit values are useful for return codes, error categories and anything that must match an external specification. Do not assume that assigning a value guarantees a particular memory size or binary layout.

#### <a id="sec-5-know-the-limitations-size-registers-and-bit-masks"></a>5. Know the limitations: size, registers and bit masks

##### <a id="sec-a-the-size-of-an-enum-is-not-generally-fixed"></a>A. The size of an enum is not generally fixed

The implementation chooses an integer type able to represent the enumerators. On many embedded toolchains `sizeof` of an enum is 4 bytes, but you should not assume it (it depends on the compiler and options, for example `-fshort-enums` in GCC). If a variable must occupy exactly 8 bits, use `uint8_t` with named constants and validation instead of relying on enum size.

##### <a id="sec-b-dont-use-an-enum-as-a-substitute-for-a-hardware-register-type"></a>B. Don’t use an enum as a substitute for a hardware register type

```c
#define CONTROL_REG (*(volatile uint32_t *)0x40000000U)
 
typedef enum { CLOCK_DISABLED = 0, CLOCK_ENABLED = 1 } ClockState;
 
ClockState clock_state = CLOCK_ENABLED;
CONTROL_REG = (uint32_t)clock_state;     /* illustrative only */
```

`ClockState` describes a logical choice; it does not define the size or layout of the hardware register. A real peripheral register needs the correct address, bit positions and documented write sequence.

##### <a id="sec-c-enums-are-not-bit-flags"></a>C. Enums are not bit flags

An enum is excellent for choosing one state from several alternatives. For independent options combined with bitwise OR, use bit masks:

```c
#define OPTION_RX_ENABLE  (1U << 0)
#define OPTION_TX_ENABLE  (1U << 1)
#define OPTION_DMA_ENABLE (1U << 2)
 
uint32_t options = OPTION_RX_ENABLE | OPTION_DMA_ENABLE;
```

Enums can be assigned bit-mask values, but that doesn’t make them type-safe or the best choice for flags.

#### <a id="sec-6-additional-habits"></a>6. Additional habits

- Use descriptive names: `SENSOR_DISCONNECTED` is better than `3`.
- Keep related states together: a `MotorState` enum for motor states, not mixed with communication states.
- Use `switch` for multi-state behavior; missing or unexpected cases are easier to spot in review.
- Handle unexpected values deliberately. A `default` case is often useful, though compiler warnings for unhandled enum cases (`-Wswitch`) are also valuable.
- Don’t confuse an enum’s values with its storage representation (matters for protocols, registers and persistent data).
- Use compiler warnings about enum conversions and unhandled `switch` cases to catch mistakes early.

#### <a id="sec-what-to-remember-about-enums"></a>What to remember about enums

- Enums give meaningful names to integer constants: states, modes, error categories.
- State machines are a major firmware use case: combine enums with `switch`.
- Validate values from external sources; an enum doesn’t guarantee a named state.
- Assign explicit values when a protocol or specification requires them.
- Never assume an enum’s size or use it blindly for registers and bit flags.

### <a id="sec-unions"></a>Unions

A `union` lets multiple members share the same memory location. It is useful when the same bytes need to be interpreted in different ways, or when you want to represent several possible forms of data without separate storage for each.

#### <a id="sec-1-how-a-union-works"></a>1. How a union works

```c
union SensorData {
    uint32_t raw;
    uint8_t  bytes[4];
};
```

Unlike a `struct`, whose members occupy separate memory, the members of a union overlap: `raw` uses all 4 bytes as one `uint32_t`, while `bytes` accesses the same 4 bytes individually. The union’s size is large enough for its largest member, with possible extra padding for alignment. A struct with the same members would need storage for both.

#### <a id="sec-2-writing-one-member-affects-the-others"></a>2. Writing one member affects the others

```c
union SensorData data;
data.raw = 0x12345678;
uint8_t first = data.bytes[0];   /* 0x78 on little-endian, 0x12 on big-endian */
```

The result depends on the target’s byte order. Reading a member other than the one most recently written reinterprets the stored representation through the new member’s type, so don’t treat unions as a universally portable conversion mechanism.

#### <a id="sec-3-the-most-useful-firmware-applications"></a>3. The most useful firmware applications

##### <a id="sec-a-interpreting-a-value-as-bytes"></a>A. Interpreting a value as bytes

Useful for inspecting data formats, debugging buffers or working with hardware data. When decoding protocols (CAN, UART, SPI) pay attention to the specified byte order and prefer explicit shifts and masks; a union alone does not make data portable between architectures.

##### <a id="sec-b-representing-mutually-exclusive-data-tagged-union"></a>B. Representing mutually exclusive data (tagged union)

```c
typedef enum { CMD_SET_SPEED, CMD_GET_STATUS } CommandType;
 
typedef struct {
    CommandType type;
    union {
        uint16_t speed_rpm;
        uint8_t  status_code;
    } data;
} MotorCommand;
 
MotorCommand cmd;
cmd.type = CMD_SET_SPEED;
cmd.data.speed_rpm = 1500;
```

The `type` field says which union member is meaningful. This is a tagged (or discriminated) union. The program must keep the tag consistent with the member in use; C does not enforce it. The pattern is common in command handlers, communication messages and state machines.

##### <a id="sec-c-saving-ram"></a>C. Saving RAM

If you have three 32-byte representations but need only one at a time, a union holding all three needs 32 bytes instead of 96. This can matter on memory-constrained microcontrollers.

#### <a id="sec-4-what-to-be-careful-about"></a>4. What to be careful about

- Only one member’s value is normally active at a time; writing one overwrites the shared storage.
- A union doesn’t convert data. It provides overlapping storage, not a conversion operation.
- Byte order matters when reinterpreting an integer as bytes.
- Padding and alignment still matter; a union’s layout doesn’t automatically match a protocol or register specification.
- Type-punning rules differ between C and C++; verify the language standard and compiler documentation for portable or safety-critical code.
- Don’t assume a union is the right way to define a memory-mapped peripheral register. Use the vendor’s definitions and recommended access methods.

#### <a id="sec-5-what-to-remember-about-unions"></a>5. What to remember about unions

| Concept | What you should know |
|---|---|
| Shared memory | All union members overlap in memory. |
| Size | Large enough for its largest member, including any necessary padding. |
| Practical use | Alternative data representations and mutually exclusive data; sometimes memory savings. |
| Safe usage | Track which member is valid, and account for byte order, layout and compiler rules. |

Learn to recognize unions and confidently use a tagged union like `MotorCommand`. That is more valuable initially than memorizing obscure union rules. Comparison: a `struct` groups values stored separately, a `union` overlays alternative representations, and bit fields describe groups of bits with implementation-dependent layout.

### <a id="sec-function-pointers"></a>Function pointers

Understand function pointers well enough to recognize them in existing code, use them to handle hardware events, and understand why drivers and embedded libraries rely on them.

#### <a id="sec-1-what-is-a-function-pointer"></a>1. What is a function pointer?

A normal pointer stores the address of data. A function pointer stores the address of a function, allowing you to call it indirectly.

```c
void turn_on_led(void) { /* turn on the LED */ }
 
void (*action)(void);        /* declare */
action = turn_on_led;        /* assign  */
action();                    /* call: runs turn_on_led() */
 
action = &turn_on_led;       /* equivalent forms */
(*action)();
```

Breaking down `void (*action)(void);`: `action` is the name; `(*action)` means it is a pointer; the leading `void` is the return type; `(void)` means no arguments. The key idea: a function pointer lets you choose which function to execute at runtime.

#### <a id="sec-2-function-pointer-types-must-match"></a>2. Function pointer types must match

The type describes both the return type and the parameter types.

```c
/* pointer to a function taking two ints, returning int */
int (*calculate)(int, int);
 
int add(int a, int b) { return a + b; }
 
calculate = add;
int result = calculate(3, 4); /* 7 */
```

Calling a function through a pointer of an incompatible type is undefined behavior. In firmware, callbacks must match the signatures expected by drivers, libraries and interrupt-related APIs.

#### <a id="sec-3-why-function-pointers-are-useful-in-firmware"></a>3. Why function pointers are useful in firmware

##### <a id="sec-a-callbacks-running-code-when-an-event-occurs"></a>A. Callbacks: running code when an event occurs

This is probably the most important application. A UART driver receives a byte and your application decides what to do, without hardcoding application behavior into the driver.

```c
typedef void (*UartCallback)(uint8_t data);
 
static UartCallback uart_callback = NULL;
 
void uart_register_callback(UartCallback callback)
{
    uart_callback = callback;
}
 
/* application code */
void handle_uart_data(uint8_t data) { /* process received data */ }
uart_register_callback(handle_uart_data);
 
/* inside the driver, when a byte arrives */
if (uart_callback != NULL) {
    uart_callback(data);
}
```

Sequence: the UART driver receives a byte, invokes the registered function pointer, and the application processes the byte. The driver handles the hardware, the application decides what the byte means, and the same driver can be reused across projects. This pattern appears throughout embedded software: UART, SPI, timers, ADC conversions, GPIO events and communication stacks.

**Caveat:** A callback invoked from an interrupt context must be suitable for interrupt execution: short, non-blocking, and respecting the system’s thread-safety requirements.

##### <a id="sec-b-hardware-abstraction-and-interchangeable-implementations"></a>B. Hardware abstraction and interchangeable implementations

```c
int read_temperature_sensor_A(void) { return 25; }
int read_temperature_sensor_B(void) { return 30; }
 
int (*read_temperature)(void) = read_temperature_sensor_A;
int temperature = read_temperature();     /* application code stays the same */
 
read_temperature = read_temperature_sensor_B;   /* swap the implementation */
```

Useful for supporting different MCUs or peripheral implementations, creating mock functions for unit tests, and separating hardware-specific code from application logic. In production this can be part of a driver interface or HAL, though not every HAL uses function pointers internally.

##### <a id="sec-c-state-machines-and-operation-tables"></a>C. State machines and operation tables

```c
void handle_idle(void);
void handle_running(void);
void handle_error(void);
 
void (*state_handler[])(void) = { handle_idle, handle_running, handle_error };
 
state_handler[current_state]();    /* assumes states are numbered 0, 1, 2 */
```

This dispatches behavior without a long `switch`. The state value must be validated before indexing, because an invalid state causes an out-of-bounds access and undefined behavior. For small state machines a `switch` may be clearer; tables become useful with many states.

#### <a id="sec-4-typedef-making-function-pointers-readable"></a>4. typedef: making function pointers readable

```c
void (*callback)(uint8_t);            /* without typedef */
 
typedef void (*Callback)(uint8_t);    /* with typedef    */
Callback callback;
 
void register_callback(Callback callback);
```

The `typedef` creates an alias for a function pointer type, not for the function itself. This is very common in embedded APIs because it makes callback signatures easier to reuse and document.

#### <a id="sec-5-firmware-specific-pitfalls"></a>5. Firmware-specific pitfalls

| Pitfall | What you need to know |
|---|---|
| Null function pointers | A pointer initialized to `NULL` must not be called. Check it if registration is optional. |
| Incorrect function signatures | The function must have a compatible type with the pointer. Do not force compatibility with casts. |
| Lifetime and registration | Ensure the callback remains valid and that the object or state it accesses stays alive. |
| Interrupt context | A callback called from an ISR must not perform unsuitable blocking or time-consuming operations. |
| Shared data | If a callback and another execution context access shared data, consider race conditions, synchronization and the relevant `volatile` or atomic requirements. |
| Execution time | Indirect calls can have different optimization and timing characteristics from direct calls. Measure when timing is critical. |

### <a id="sec-const"></a>const

In firmware, `const` helps you prevent accidental modification of data, communicate which functions may change what, and work safely with memory-mapped hardware and pointers.

#### <a id="sec-1-const-variables-values-that-should-not-change"></a>1. const variables: values that should not change

```c
const uint32_t MAX_RETRIES = 3;
MAX_RETRIES = 5;    /* compile error */
```

Firmware often contains fixed values: hardware configuration, calibration constants, buffer sizes and timing parameters, lookup tables, protocol identifiers.

```c
const uint32_t ADC_REFERENCE_MV = 3300;
const uint32_t SAMPLE_PERIOD_MS = 10;
```

**Important:** `const` prevents modification through that particular object or access path. It does not necessarily mean the data is stored in flash, nor does it guarantee the value cannot change through another mechanism.

#### <a id="sec-2-const-with-pointers-the-most-important-distinction"></a>2. const with pointers: the most important distinction

There are two different things you can make constant: the data pointed to, and the pointer itself.

```c
uint8_t buffer[] = {10, 20, 30};
 
const uint8_t *data1 = buffer;          /* pointer to const data */
data1 = buffer + 1;                     /* OK  */
/* *data1 = 50; */                      /* not allowed */
 
uint8_t * const data2 = buffer;         /* constant pointer */
*data2 = 50;                            /* OK  */
/* data2++; */                          /* not allowed */
 
const uint8_t * const data3 = buffer;   /* constant pointer to const data */
/* neither *data3 = 50; nor data3++; is allowed */
```

Reading rule: `const uint8_t *data` reads as "data is a pointer to a `uint8_t` that I cannot modify through this pointer"; `uint8_t * const data` reads as "data is a pointer that I cannot redirect".

Why this matters: `void UART_Transmit(const uint8_t *data, uint16_t length);` promises not to modify the buffer, so the same function can transmit from a mutable buffer or from read-only data. The qualifier documents the contract and lets the compiler catch accidental writes.

#### <a id="sec-3-const-in-function-parameters-and-return-values"></a>3. const in function parameters and return values

**Input parameters.** `uint16_t CalculateAverage(const uint16_t *samples, uint16_t count);` can read the samples but not modify them through `samples`. Useful for ADC sample buffers, sensor readings, configuration structures, data packets and lookup tables. The same idea applies to structs: `void PrintConfig(const DeviceConfig *config);`

**Return values.** For scalars, `const` on a by-value return (`const uint32_t GetTemperature(void);`) provides no meaningful protection. Returning a pointer to constant data is useful: `const DeviceConfig *GetConfig(void);` lets the caller inspect without modifying.

#### <a id="sec-4-const-and-memory-mapped-hardware-registers"></a>4. const and memory-mapped hardware registers

```c
#define UART_STATUS (*(volatile const uint32_t *)0x40001000U)
 
uint32_t status = UART_STATUS;   /* read allowed */
/* UART_STATUS = 0; */           /* write not allowed */
```

- `const`: your code must not write to the register through this expression.
- `volatile`: the compiler must treat accesses as observable operations that may reflect changes outside ordinary program flow.

`const` does not replace `volatile`, and `volatile` does not make an object constant. In real projects use the vendor’s register definitions: some registers are read-only, some write-only, and others have write-to-clear behavior.

#### <a id="sec-5-const-and-lookup-tables"></a>5. const and lookup tables

```c
const uint16_t adc_to_millivolts[] = { 0, 805, 1611, 2417, 3222 };
 
uint16_t voltage = adc_to_millivolts[2];
/* adc_to_millivolts[2] = 2000; */   /* not allowed */
```

On many microcontrollers, constant data can be placed in flash by the compiler and linker, but `const` does not by itself guarantee the physical location. Placement depends on the target, toolchain, linker configuration and object type.

#### <a id="sec-6-const-does-not-mean-thread-safe-or-interrupt-safe"></a>6. const does not mean thread-safe or interrupt-safe

`const uint32_t *sensor_data;` doesn’t guarantee the underlying data never changes: another pointer, an interrupt handler, DMA or hardware may change it. `const` provides no atomic access, mutual exclusion, protection against concurrent modification, ISR/main-loop synchronization, or protection against DMA modifying a buffer. A DMA controller can update a RAM buffer while your code reads it through a pointer to const; the pointer only prevents your code from writing through it. You still need synchronization, ownership rules, hardware guarantees and possibly cache maintenance.

#### <a id="sec-7-practical-rules"></a>7. Practical rules

- Use `const` for data that should not be modified, especially configuration values, fixed tables and read-only inputs.
- Use pointers to const for functions that only read data: `void ProcessSamples(const uint16_t *samples);`
- Distinguish the two pointer forms: `const uint8_t *p` protects the data through `p`; `uint8_t * const p` protects the pointer itself.
- Understand `const volatile` for read-only hardware registers.
- Do not mistake `const` for memory protection or synchronization.

### <a id="sec-static"></a>static

`static` means two different things in C depending on where you use it. Both are heavily used in firmware.

#### <a id="sec-1-static-local-variables-persistent-state-inside-a-function"></a>1. static local variables: persistent state inside a function

A normal local variable lives on the stack and is recreated on every call. A `static` local variable lives in static storage (`.data` or `.bss`), is initialized once, and keeps its value between calls.

```c
uint32_t next_sample_id(void)
{
    static uint32_t counter = 0;   /* initialized once, lives for the whole program */
    return ++counter;
}
```

- The initializer must be a constant expression, and it is applied once (at startup), not on each call.
- A static local without an initializer is zero-initialized.
- Its scope is still the function, but its lifetime is the whole program.

Trade-offs: it permanently consumes RAM; the function now has hidden state, which makes it non-reentrant and not safe to call from both an ISR and the main loop without protection; and it is harder to unit test. Prefer passing a state struct into the function (the "object" pattern) when the state matters to callers.

#### <a id="sec-2-static-at-file-scope-internal-linkage-module-privacy"></a>2. static at file scope: internal linkage (module privacy)

Outside a function, `static` limits a variable or function to the current `.c` file (internal linkage). Other files cannot see it, even with `extern`. This is how you hide implementation details in C.

```c
/* uart.c */
static uint8_t rx_buffer[64];          /* private to uart.c */
static volatile uint8_t rx_count;      /* private, shared with the ISR */
static void uart_clear_flags(void);    /* private helper function */
 
void uart_init(void)  { /* public: declared in uart.h */ }
```

Why it matters:

- **Encapsulation:** the public API is only what is declared in the header; everything else is private.
- **No name collisions:** two modules can each have a `static` function named `reset()` without a linker error.
- **Better optimization:** the compiler knows no other file uses the symbol, so it can inline or remove it.

**Firmware habit:** Make every function and global in a `.c` file `static` unless it is declared in that module’s header. A non-static global has external linkage, and any file can reach it with `extern`.

#### <a id="sec-3-combining-static-with-const-and-volatile"></a>3. Combining static with const and volatile

```c
/* private lookup table */
static const uint16_t sine_table[] = { 0, 1608, 3212, 4808 };
/* private, updated by an ISR */
static volatile uint32_t tick_count;
```

`static const` data is typically placed in flash (`.rodata`), so it costs no RAM. `static volatile` is the usual form for a module-private variable shared with an interrupt handler.

#### <a id="sec-4-static-inline-in-headers"></a>4. static inline in headers

Small helper functions defined in a header are normally written `static inline` so that each `.c` file gets its own private copy and no duplicate-symbol link error occurs. You will see this throughout CMSIS and vendor headers.

#### <a id="sec-quick-reference"></a>Quick reference

| Declaration | Meaning |
|---|---|
| `static int x;` inside a function | Persistent variable, function scope, program lifetime |
| `static int x;` at file scope | File-private global (internal linkage) |
| `static void f(void)` | File-private function |
| `int x;` at file scope (no static) | Global visible to every file (external linkage) |
| `static const T table[]` | File-private read-only table, usually in flash |

### <a id="sec-volatile"></a>volatile

`volatile` is one of the most misunderstood qualifiers in embedded C. It solves one specific problem, and it is important to know exactly what it does and does not do.

#### <a id="sec-1-what-volatile-does"></a>1. What volatile does

By default, the compiler assumes that a variable only changes when your code changes it. So it is free to keep the value in a CPU register, skip repeated reads, merge writes or remove "useless" accesses. `volatile` tells the compiler that the value can change (or that an access has an effect) outside what it can see, so **every access written in the source must actually happen, in the order written** relative to other volatile accesses.

```c
uint8_t data_ready = 0;               /* BUG: not volatile */
 
void USART1_IRQHandler(void)
{
    data_ready = 1;                   /* set in the interrupt */
}
 
int main(void)
{
    /* with optimization, may be read once -> infinite loop */
    while (!data_ready) { }
    /* process data */
}
```

With optimization enabled, the compiler sees no write to `data_ready` inside the loop, concludes it can never change, and may read it only once. The fix is `volatile uint8_t data_ready = 0;`, which forces a fresh read on each iteration.

#### <a id="sec-2-case-a-memory-mapped-hardware-registers"></a>2. Case A: memory-mapped hardware registers

```c
#define UART_STATUS (*(volatile uint32_t *)0x40001000u)
#define UART_DATA   (*(volatile uint32_t *)0x40001004u)
 
while ((UART_STATUS & TX_READY) == 0) { }   /* must re-read the register every time */
UART_DATA = 'A';
/* two writes; the compiler must not merge them */
UART_DATA = 'B';
/* a read with a side effect (e.g. clears a flag) is kept */
(void)UART_DATA;
```

Hardware changes status registers on its own, writes to data registers cause actions (each write sends a byte), and some reads have side effects. Without `volatile` the compiler could drop or reorder any of these accesses.

#### <a id="sec-3-case-b-variables-shared-between-an-isr-and-the-main-code"></a>3. Case B: variables shared between an ISR and the main code

```c
/* incremented in SysTick ISR, read in main */
static volatile uint32_t tick_count;
/* ring buffer indices: ISR writes head, main writes tail */
static volatile uint8_t  rx_head, rx_tail;
static uint8_t           rx_buf[64];
```

Anything written in one execution context (ISR) and read in another (main loop or an RTOS task) needs `volatile`, otherwise the reader may use a stale cached value. The same applies to buffers written by DMA: the compiler cannot see the DMA controller writing memory.

#### <a id="sec-4-what-volatile-does-not-do"></a>4. What volatile does NOT do

This is the most important part, and a common interview topic. `volatile` is only an instruction to the compiler about accesses to one object.

- **It does not make operations atomic.** `volatile uint32_t counter; counter++;` is a read, an increment and a write. An interrupt can occur between those steps and an update can be lost. Aligned 32-bit loads and stores are single instructions on Cortex-M, but `++`, `|=` and `&=` are not. A 64-bit value on a 32-bit MCU is never read atomically.
- **It is not a synchronization mechanism.** It is not a mutex, a lock or a memory barrier. It does not stop an ISR from interrupting a multi-step operation, and it does not protect a group of related variables from being read half-updated.
- **It does not order accesses relative to non-volatile accesses**, and it only constrains the compiler, not the CPU. On some cores and buses you may also need barrier instructions (such as `__DMB()` or `__DSB()` in CMSIS), for example after clearing an interrupt flag or when sharing memory with DMA, and cache maintenance on cores with data caches.
- **It does not make an object const, or give you memory protection.**

To protect multi-step access to shared data, use a real mechanism:

```c
/* Short critical section on Cortex-M using CMSIS: briefly mask interrupts */
uint32_t primask = __get_PRIMASK();   /* remember the current state */
__disable_irq();
uint32_t snapshot = shared_total;     /* multi-step access is now safe from the ISR */
__set_PRIMASK(primask);               /* restore (don't blindly re-enable) */
```

Other options: C11 `<stdatomic.h>` atomics, lock-free single-producer/single-consumer ring buffers (where only one side writes each index), or RTOS primitives such as mutexes, semaphores and queues (note: mutexes cannot be taken from an ISR; use ISR-safe queue/notification APIs).

#### <a id="sec-5-where-the-volatile-goes-in-a-pointer-declaration"></a>5. Where the volatile goes in a pointer declaration

```c
/* pointer to volatile data  <- typical for registers */
volatile uint32_t *reg_a;
/* volatile pointer to normal data (rare) */
uint32_t * volatile ptr_b;
/* fixed register address */
volatile uint32_t * const reg_c = (volatile uint32_t *)0x40000000u;
```

For hardware registers you almost always want "pointer to volatile data". For read-only status registers, combine with `const`: `volatile const uint32_t *`.

#### <a id="sec-6-dont-overuse-it"></a>6. Don’t overuse it

- Putting `volatile` on every variable "to be safe" defeats optimization and hides design problems.
- An ordinary local variable, or data used in only one execution context, doesn’t need it.
- `for (volatile int i = 0; i < N; i++) {}` does produce a delay, but the duration depends on compiler and clock settings. Use a hardware timer or `HAL_Delay()` instead.

#### <a id="sec-7-decision-table"></a>7. Decision table

| Situation | volatile? |
|---|---|
| Memory-mapped peripheral register | Yes |
| Variable written in an ISR and read in main (or vice versa) | Yes, plus atomicity/protection if access is multi-step or wider than the CPU word |
| Buffer written by DMA | Yes (or equivalent), plus barriers/cache maintenance where needed |
| Ordinary local or single-context variable | No |
| Data shared between RTOS tasks | Not enough on its own: use a mutex, queue or atomic |
| Making `counter++` safe | No: volatile is not atomic; use a critical section or atomic |

**One-sentence summary:** `volatile` tells the compiler a value can change, or an access has an effect, outside its view. It does not make anything atomic, ordered between contexts or thread-safe.

### <a id="sec-bit-manipulation"></a>Bit manipulation

Firmware constantly reads and writes individual bits and groups of bits: peripheral control registers, status flags, GPIO pins, packed protocol fields. Masks and shifts give you explicit control over exactly which bits change.

#### <a id="sec-1-the-operators"></a>1. The operators

| Operator | Name | Typical use |
|---|---|---|
| `&` | AND | Test bits; clear bits (with an inverted mask); extract a field |
| `\|` | OR | Set bits; combine fields |
| `^` | XOR | Toggle bits |
| `~` | NOT | Invert a mask (to clear bits) |
| `<<` | Shift left | Move a value or mask to its bit position |
| `>>` | Shift right | Move a field down to bit 0 for reading |

**Don’t confuse:** bitwise `&`, `|` operate on every bit; logical `&&`, `||`, `!` operate on whole truth values. `!` is not `~`.

#### <a id="sec-2-set-clear-toggle-and-test-a-single-bit"></a>2. Set, clear, toggle and test a single bit

Starting from `reg = 0xB6` (binary `1011 0110`):

| Operation | Code | Result | Binary |
|---|---|---|---|
| Set bit 0 | `reg \|= (1u << 0);` | `0xB7` | `1011 0111` |
| Clear bit 1 | `reg &= ~(1u << 1);` | `0xB4` | `1011 0100` |
| Toggle bit 7 | `reg ^= (1u << 7);` | `0x36` | `0011 0110` |
| Test bit 2 | `(reg >> 2) & 1u` | `1` | bit 2 is set |

Each row starts from the original `0xB6`. Reusable macros:

```c
#define BIT(n)             (UINT32_C(1) << (n))
#define SET_BIT(reg, n)    ((reg) |=  BIT(n))
#define CLEAR_BIT(reg, n)  ((reg) &= ~BIT(n))
#define TOGGLE_BIT(reg, n) ((reg) ^=  BIT(n))
#define TEST_BIT(reg, n)   (((reg) >> (n)) & UINT32_C(1))
```

Macro hygiene: parenthesize every argument and the whole expression; remember that macro arguments can be evaluated more than once, so never pass something with side effects such as `i++`; and use an unsigned constant (`1u`, `UINT32_C(1)`) so that shifting into bit 31 is well defined. Small `static inline` functions are a safer alternative and give you type checking.

#### <a id="sec-3-multi-bit-fields-mask-shift-clear-then-set"></a>3. Multi-bit fields: mask, shift, clear, then set

##### <a id="sec-what-is-a-mask"></a>What is a mask?

A mask is a constant whose 1-bits mark the bit positions you want to work on, while its 0-bits mark the positions you want to ignore or leave untouched. You combine a mask with a register value using a bitwise operator, and the operator decides what happens to the masked bits:

| Goal | Expression | Effect |
|---|---|---|
| Keep (extract) the field | `reg & MASK` | Bits under the mask are kept; every other bit becomes 0 |
| Clear the field | `reg & ~MASK` | Bits under the mask become 0; every other bit is unchanged |
| Set bits | `reg \| MASK` | Bits under the mask become 1; every other bit is unchanged |
| Toggle bits | `reg ^ MASK` | Bits under the mask flip; every other bit is unchanged |

Think of the mask as a stencil laid over the register: only the bits showing through the holes (the 1s) are affected. A single-bit mask such as `(1u << 3)` selects one bit; a multi-bit mask such as `0x3u << 2` selects a group.

Example: the field `MODE` occupies bits 3:2, so `MODE_MASK = 0x3u << 2 = 0x0C` (binary `0000 1100`). With `reg = 0xB6` (`1011 0110`):

| Step | Calculation | Result |
|---|---|---|
| Read the field | `reg & MODE_MASK` | `0000 0100` (`0x04`) |
| Shift it down to bit 0 | `0x04 >> 2` | `1`, so MODE = 1 |
| Clear the field | `reg & ~MODE_MASK` (`~MODE_MASK` = `1111 0011`) | `1011 0010` (`0xB2`) |
| New value for MODE = 2 | `(2u << 2) & MODE_MASK` | `0000 1000` (`0x08`) |
| Insert it | `0xB2 \| 0x08` | `1011 1010` (`0xBA`) |

The code below does exactly these steps. Using a mask also means the field’s position and width are defined once, in one named constant, rather than as magic numbers scattered through the code.

```c
#define MODE_POS   2u
#define MODE_MASK  (0x3u << MODE_POS)         /* bits 3:2 */
 
/* write: clear the field, then insert the new value */
reg = (reg & ~MODE_MASK) | ((mode << MODE_POS) & MODE_MASK);
 
/* read: isolate the field, then shift it down to bit 0 */
uint32_t mode = (reg & MODE_MASK) >> MODE_POS;
```

Always clear the field before inserting the new value; `|=` alone only sets bits and can never clear old ones. Masking the new value with `MODE_MASK` prevents an out-of-range value from corrupting neighbouring bits.

#### <a id="sec-4-patterns-you-will-use-on-real-hardware"></a>4. Patterns you will use on real hardware

##### <a id="sec-odr-vs-bsrr-stm32-gpio"></a>ODR vs BSRR (STM32 GPIO)

Each STM32 GPIO port has two registers that control the output pins, and they are directly related. **\`ODR\` (Output Data Register)** holds the current output level of the port’s 16 pins: bit 5 of `ODR` is the level driven on pin PA5 (1 = high, 0 = low). **\`BSRR\` (Bit Set/Reset Register)** is a write-only register with no state of its own; writing to it tells the hardware to change specific bits of `ODR`.

| `BSRR` bits | Name | Effect when you write a 1 |
|---|---|---|
| 0 to 15 | BSx (set) | Sets the matching `ODR` bit to 1 |
| 16 to 31 | BRx (reset) | Clears the matching `ODR` bit to 0 |

Writing a 0 to any `BSRR` bit does nothing, so you list only the pins you want to change and every other pin is left alone. The `+ 16` in `BSRR = (1u << (5 + 16));` simply selects the reset half of the register for pin 5. Assuming `ODR` currently holds `0x0009` (pins 0 and 3 high):

| Statement | `ODR` afterwards | Result |
|---|---|---|
| `GPIOA->ODR \|= (1u << 5);` | `0x0029` | Pin 5 set, others kept, but it is a read-modify-write |
| `GPIOA->ODR = (1u << 5);` | `0x0020` | No read, but pins 0 and 3 are forced low |
| `GPIOA->BSRR = (1u << 5);` | `0x0029` | Pin 5 set, others kept, no read |
| `GPIOA->BSRR = (1u << (5 + 16));` | `0x0009` | Pin 5 cleared, others kept, no read |

Because the hardware applies the `BSRR` change as one operation, an interrupt cannot slip in between a read and a write. Prefer `BSRR` for changing individual pins, and use `ODR` when you genuinely want to write the whole port at once.

- **Read-modify-write:** `GPIOA->ODR |= (1u << 5);` reads the register, changes bit 5 and writes it back. This is fine for simple registers, but not atomic: an ISR touching the same register between the read and write can be overwritten.
- **Atomic set/reset registers:** many MCUs offer a way to avoid read-modify-write. On STM32 GPIO, `GPIOA->BSRR = (1u << 5);` sets pin 5 and `GPIOA->BSRR = (1u << (5 + 16));` resets it, in a single write that leaves other pins untouched.
- **Write-one-to-clear (W1C) flags:** some status flags are cleared by writing a 1 to their bit; writing a 0 leaves the flag unchanged. The hardware treats each written bit as a separate instruction, roughly `STATUS_new = STATUS_old & ~value_written`. The access type is defined per bit in the reference manual (look for "rc_w1" or "write 1 to clear").
    - To clear only the error flag, write a value with a 1 on that bit and 0 elsewhere: `STATUS = FLAG_ERR;`
    - Avoid `STATUS |= FLAG_ERR;` on W1C bits. The `|=` reads every flag that is currently set and writes those 1s back, so it clears all of them, including flags you haven’t handled yet.
    - Example with `FLAG_RXDONE` (bit 0) and `FLAG_ERR` (bit 1) both set (`0000 0011`): `STATUS = FLAG_ERR;` leaves `0000 0001`, but `STATUS |= FLAG_ERR;` leaves `0000 0000`.
- **Check a flag:** `if ((STATUS & FLAG_READY) != 0u) { ... }`
- **Extract a byte:** shift the byte you want down to bits 7:0, then mask off everything above it with `0xFF`: `(value >> (8 * n)) & 0xFFu`, where `n = 0` is the lowest byte. For `value = 0x1234ABCD`, `n = 1` gives `0xAB`.
    - Storing it in a byte: `uint8_t b = (uint8_t)((value >> 8) & 0xFFu);`. The cast alone would also drop the upper bits, but the mask makes the intent explicit.

#### <a id="sec-5-common-pitfalls"></a>5. Common pitfalls

| Pitfall | What to do |
|---|---|
| Operator precedence: `if (reg & MASK == 0)` | `==` binds tighter than `&`. Always write `if ((reg & MASK) == 0u)`. |
| Shifting a signed `1`: `1 << 31` | Signed overflow is undefined behavior. Use `1u << 31` (or `UINT32_C(1)`). |
| Shifting by the type width or more | Shifting a 32-bit value by 32 or more is undefined. Keep the shift below the width. |
| `~` on small types | `uint8_t m = 0x0F; ~m` is promoted to `int` (`0xFFFFFFF0`), so `~m == 0xF0` is false. Cast the result back: `(uint8_t)~m`. |
| Right-shifting negative signed values | Implementation-defined. Do bit work on unsigned types. |
| Assembling bytes: `b[3] << 24` | `uint8_t` is promoted to signed `int`, so a high byte of 0x80 or more overflows. Cast first: `(uint32_t)b[3] << 24`. |
| Forgetting the mask when inserting a field | Mask the new value so it can’t spill into neighbouring bits. |

##### <a id="sec-pitfalls-explained"></a>Pitfalls explained

**\`~\` on small types.** C does arithmetic at `int` width or wider, so before most operators (including `~`) any operand smaller than `int` goes through the integer promotions: a `uint8_t` is converted to `int` first. With a 32-bit `int`, `m = 0x0F` becomes `0x0000000F`, and `~` then flips all 32 bits, giving `0xFFFFFFF0` (the `int` value −16), not `0xF0`. Comparing that with `0xF0` (240) is false. Casting the result back to 8 bits keeps only the low byte and fixes it.

```c
uint8_t m = 0x0F;
if (~m == 0xF0) { }            /* false: ~m is the int 0xFFFFFFF0 */
if ((uint8_t)~m == 0xF0u) { }  /* true: the cast keeps only the low 8 bits */
```

**Assembling bytes with \`b\[3\] &lt;&lt; 24\`.** For the same reason, `b[3]` (a `uint8_t`) is promoted before the shift. The promotion goes to \*signed\* `int` because every `uint8_t` value (0 to 255) fits in an `int`. A "high byte of 0x80 or more" is a byte whose top bit (bit 7) is 1, so its value is 128 or greater (binary `1xxx xxxx`). Shifting left by 24 moves that bit into bit 31, which is the sign bit of a 32-bit `int`. `0x80 << 24` is 2,147,483,648, which is larger than the biggest `int` (2,147,483,647), so the result can’t be represented. Signed overflow is undefined behavior, even though it often appears to work on a given compiler. A byte below `0x80`, such as `0x7F`, gives `0x7F000000`, which fits, so the bug only shows up for some data. Casting first makes the shift happen on an unsigned 32-bit value, where this is well defined:

```c
uint32_t bad  = b[3] << 24;             /* undefined behavior when b[3] >= 0x80 */
uint32_t good = (uint32_t)b[3] << 24;   /* well defined for every byte value    */
```

(`b[1] << 8` and `b[2] << 16` can’t overflow an `int`, but casting all of them keeps the code consistent.)

**Forgetting the mask when inserting a field.** Shifting a value into position doesn’t limit how many bits it has. If the new value is bigger than the field allows, its extra bits land in the neighbouring bits. Take a 2-bit `MODE` field in bits 3:2 (`MODE_MASK = 0x0C`) and `reg = 0xA2` (`1010 0010`), with an invalid `mode = 5` (`101`):

|  | Without `& MODE_MASK` | With `& MODE_MASK` |
|---|---|---|
| Shifted value | `5 << 2` = `0001 0100` | `(5 << 2) & 0x0C` = `0000 0100` |
| Cleared register | `1010 0010` | `1010 0010` |
| After OR-ing in | `1011 0110` (`0xB6`) | `1010 0110` (`0xA6`) |
| Effect | Bit 4, which belongs to another field, was changed from 0 to 1 | Bit 4 untouched; only the MODE bits changed |

Without the mask, the extra bit corrupts whatever field bit 4 controls (it could be an enable bit that turns something on). The mask contains the damage to the field you meant to write. It doesn’t make an invalid value correct (MODE ends up as 1, not 5), so still validate values that come from outside the function.

#### <a id="sec-6-handy-idioms"></a>6. Handy idioms

```c
/* power of two? */
bool is_pow2 = (x != 0u) && ((x & (x - 1u)) == 0u);
 
/* ring buffer index wrap when SIZE is a power of two (no modulo or branch) */
head = (head + 1u) & (BUFFER_SIZE - 1u);
 
/* assemble a 32-bit little-endian value from bytes */
uint32_t v = (uint32_t)b[0] | ((uint32_t)b[1] << 8)
           | ((uint32_t)b[2] << 16) | ((uint32_t)b[3] << 24);
```

- **Power of two check:** a power of two has exactly one bit set (`1000`). Subtracting 1 clears that bit and sets every bit below it (`0111`), so `x & (x - 1)` is 0. For any other value, such as `1010`, the highest bit survives (`1010 & 1001 = 1000`). The `x != 0u` test is needed because `0 & (0 - 1)` is also 0, which would wrongly report 0 as a power of two.
- **Ring buffer wrap:** if `BUFFER_SIZE` is a power of two (say 8), then `BUFFER_SIZE - 1` (`0111`) is a mask of the low bits. Incrementing and then masking keeps the index in range: `(7 + 1) & 7 = 8 & 7 = 0`, so it wraps to the start. It does the same job as `% BUFFER_SIZE` without a division or a branch, but it only works when the size is a power of two and the index is unsigned.
- **Assembling a little-endian value:** the byte at index 0 is the least significant, so each byte is moved to its position by shifting (0, 8, 16, 24 bits) and the results are OR-ed together. Each byte is cast to `uint32_t` first to avoid the promotion problem described above. For `b = {0xE8, 0x03, 0x00, 0x00}` the result is `0xE8 | 0x0300 = 0x03E8` (1000). This is the reverse of the `encode_sensor_data` function in the Structs section.

**Habit:** Name every mask and position (`MODE_POS`, `MODE_MASK`) instead of scattering magic numbers like `0x0C`. It makes register code readable and checkable against the reference manual.

### <a id="sec-integer-widths-signedness-overflow-and-implicit-conversions"></a>Integer widths, signedness, overflow and implicit conversions

Many subtle firmware bugs come from integer behavior that looks harmless in source code. The goal is to know the size of every value, whether it is signed, and what the compiler converts behind your back.

#### <a id="sec-1-use-fixed-width-types"></a>1. Use fixed-width types

The size of `int` and `long` depends on the platform (16-bit on some MCUs, 32-bit on ARM Cortex-M). Use the types from `<stdint.h>` when the width matters, which in firmware is almost always.

| Type | Range | Typical firmware use |
|---|---|---|
| `uint8_t` | 0 to 255 | Bytes, buffers, small counters |
| `int8_t` | −128 to 127 | Small signed values |
| `uint16_t` | 0 to 65,535 | 16-bit registers, ADC samples, CAN IDs |
| `int16_t` | −32,768 to 32,767 | Signed sensor data |
| `uint32_t` | 0 to 4,294,967,295 | 32-bit registers, timestamps, tick counters |
| `int32_t` | −2,147,483,648 to 2,147,483,647 | Signed arithmetic |
| `uint64_t` | 0 to about 1.8 × 10^19 | Rare; slower on 32-bit MCUs and not atomic |

Also useful: `size_t` (result of `sizeof`, an unsigned type for sizes and indices), `uintptr_t` (integer wide enough to hold a pointer) and `bool` from `<stdbool.h>`. Rule of thumb: use **unsigned** types for registers, bit manipulation and raw data; use **signed** types only when negative values are meaningful (temperatures, errors, deltas).

#### <a id="sec-2-signedness-and-overflow"></a>2. Signedness and overflow

- **Unsigned overflow is well defined:** it wraps modulo 2^N. `uint8_t x = 255; x++;` gives `0`.
- **Signed overflow is undefined behavior.** `int32_t y = INT32_MAX; y++;` may do anything, and the optimizer is allowed to assume it never happens.

Wrap-around is useful. Tick counters are compared by subtraction so they keep working when the counter rolls over:

```c
uint32_t start = HAL_GetTick();
/* ... */
if ((uint32_t)(HAL_GetTick() - start) >= 100u) {   /* correct even across rollover */
    /* 100 ms elapsed */
}
```

Do not write `HAL_GetTick() >= start + 100u`; it breaks at rollover.

#### <a id="sec-3-integer-promotion-and-the-usual-arithmetic-conversions"></a>3. Integer promotion and the usual arithmetic conversions

Before arithmetic, any operand smaller than `int` is promoted to `int`. When types are mixed, they are converted to a common type by fixed rules. The key points:

- `uint8_t` and `uint16_t` values are promoted to `int` (on 32-bit targets) before `+`, `-`, `*`, `<<` and `~`.
- If one operand is unsigned and the other signed of the same or lower rank, the **signed operand is converted to unsigned**.
- The result of the arithmetic has the promoted type; truncation happens only on assignment to a narrower variable.

```c
uint8_t a = 200, b = 100;
uint16_t sum16 = a + b;      /* 300: computed as int, no wraparound */
uint8_t  sum8  = a + b;      /* 300 truncated to 44 (300 mod 256) */
```

#### <a id="sec-4-the-signed-unsigned-comparison-trap"></a>4. The signed/unsigned comparison trap

```c
int32_t  a = -1;
uint32_t b = 1;
if (a < b) { /* NOT executed: a is converted to 4294967295 */ }
 
/* infinite loop: unsigned i is always >= 0 */
for (uint8_t i = 10; i >= 0; i--) { }
 
if (len - sizeof(header) < 0) { }         /* never true: size_t is unsigned */
```

This is the signed/unsigned bug mentioned in the Debug section. Fixes: keep both sides the same signedness, compare before subtracting (`if (len < sizeof(header))`), and turn on `-Wsign-compare`.

#### <a id="sec-5-narrowing-and-truncation"></a>5. Narrowing and truncation

Assigning a wider value to a narrower type discards the upper bits. For unsigned types this is well defined; for out-of-range signed values the result is implementation-defined. Make intent visible with an explicit cast, and be deliberate about where conversions happen.

```c
uint16_t adc = 4095;                                  /* 12-bit ADC reading */
uint32_t mv  = (uint32_t)adc * 3300u / 4095u;         /* widen BEFORE multiplying */
```

`4095 * 3300 = 13,513,500` does not fit in 16 bits, so on a platform with 16-bit `int` an unwidened multiplication would overflow. Also multiply before dividing in integer math, otherwise you lose precision (`adc / 4095 * 3300` is almost always 0).

#### <a id="sec-6-literals-and-suffixes"></a>6. Literals and suffixes

- `0x80000000` has type `unsigned int` (on 32-bit `int`), but `2147483648` in decimal does not fit in `int`; use `u`/`UL` suffixes to be explicit: `3300u`, `1UL << 31`.
- Prefer `UINT32_C(...)` or the `u` suffix for masks. A plain `1` is a signed `int`.

#### <a id="sec-7-detect-overflow-before-it-happens"></a>7. Detect overflow before it happens

```c
/* safe unsigned add: check headroom first */
if (a > UINT16_MAX - b) { /* would overflow */ }
else { sum = (uint16_t)(a + b); }
```

#### <a id="sec-8-let-the-compiler-help"></a>8. Let the compiler help

Build with strong warnings and fix every one: `-Wall -Wextra -Wconversion -Wsign-conversion -Wsign-compare -Wshadow` (add `-Wpedantic` and `-Werror` for strict builds). `-Wconversion` is noisy with some vendor code but valuable for your own modules. Automotive projects often follow MISRA C, which restricts implicit conversions and signed/unsigned mixing for exactly these reasons.

| Trap | Rule |
|---|---|
| Unknown size of `int` | Use `stdint.h` types |
| Signed overflow | Undefined behavior; use unsigned or check first |
| Mixed signed/unsigned comparison | Signed is converted to unsigned; match types |
| Small types promote to `int` | Cast before shifting or `~`; cast results back deliberately |
| Truncation on assignment | Use explicit casts and range checks |
| Loss of precision in integer math | Widen first, multiply before dividing |

### <a id="sec-memory-layout-stack-static-global-storage-heap-code-flash"></a>Memory layout: stack, static/global storage, heap, code/flash

On a microcontroller there is usually no operating system, no virtual memory and no memory protection by default. You are responsible for where things live and how much space they use. The addresses below are typical for most STM32 devices; always confirm in the reference manual and your linker script (`.ld` file).

#### <a id="sec-1-the-big-picture"></a>1. The big picture

| Region | Typical STM32 base address | What lives there |
|---|---|---|
| Flash | `0x08000000` | Program code, constants, initial values of variables |
| SRAM | `0x20000000` | Variables, heap and stack at run time |
| Peripheral registers | `0x40000000` | Memory-mapped hardware registers (UART, GPIO, ...) |
| Core peripherals | `0xE0000000` | NVIC, SysTick, debug and system control |

#### <a id="sec-2-linker-sections"></a>2. Linker sections

When you compile, each `.c` file becomes an object file containing machine code and data. The compiler sorts everything in it into named groups called **sections**, according to what kind of thing it is (code, read-only data, initialized variables, zero-initialized variables). The **linker** then combines the sections from all the object files into one program and decides at which address each section is placed. A **linker script** (the `.ld` file in an STM32 project) tells it where.

| Section | Stored in | Contents |
|---|---|---|
| `.isr_vector` | Flash | Interrupt vector table (initial stack pointer and handler addresses) |
| `.text` | Flash | Machine code |
| `.rodata` | Flash | `const` data, string literals, lookup tables |
| `.data` | RAM at run time; initial values stored in flash | Initialized globals and statics (`int x = 5;`) |
| `.bss` | RAM | Zero-initialized (or uninitialized) globals and statics |
| Heap | RAM | Memory from `malloc()`; grows upward |
| Stack | RAM | Local variables, return addresses, saved registers; grows downward from the top of RAM |

##### <a id="sec-what-a-linker-script-does"></a>What a linker script does

It has two parts. The first describes the chip’s physical memory regions; the second says which section goes into which region:

```c
MEMORY
{
  FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 64K
  RAM   (xrw) : ORIGIN = 0x20000000, LENGTH = 20K
}
 
/* which section goes where */
.text   : { *(.text*) }    > FLASH
.rodata : { *(.rodata*) }  > FLASH
.data   : { *(.data*) }    > RAM AT> FLASH
.bss    : { *(.bss*) }     > RAM
```

`*(.text*)` means "take the `.text` sections from every object file". The `.data` line is the interesting one: the variables live in RAM, but their initial values are stored in flash, and the startup code copies them across before `main()`.

Why this matters:

- **Where things end up:** your code never says "put this in flash". The section the compiler assigns (for example `const` data into `.rodata`) plus the linker script decides it.
- **Startup code:** the startup file uses symbols defined by the linker script (such as `_sdata`, `_edata`, `_sbss`, `_ebss`) to know which RAM range to copy from flash and which to zero.
- **Stack and heap size:** they are set in the linker script (for example `_Min_Stack_Size`), so a stack overflow can come from a linker-script setting and not only from code.
- **Size reports:** the `text`, `data` and `bss` columns of `arm-none-eabi-size` are the sizes of these sections.
- **Custom placement:** a variable can be given its own section so the linker places it at a chosen location, for example calibration data:

```c
__attribute__((section(".calibration"))) const uint16_t cal_table[8] = { 0 };
```

RAM from low to high addresses is typically laid out as: `.data`, `.bss`, heap (grows up), free space, stack (grows down, starting at the top of RAM). If the heap and stack meet, memory is corrupted silently.

#### <a id="sec-3-where-does-each-variable-go"></a>3. Where does each variable go?

```c
/* .rodata  (flash) */
const uint16_t lut[] = {1, 2, 3};
/* .data    (RAM; initial value stored in flash) */
uint32_t counter = 5;
/* .bss     (RAM; zeroed at startup) */
uint32_t total;
/* .bss */
static uint8_t rx_buf[64];
 
void f(void)
{
    /* stack (or a CPU register) */
    uint32_t local = 0;
    /* .bss: persistent, not on the stack */
    static uint32_t calls;
    /* p is on the stack; the 16 bytes are on the heap */
    uint8_t *p = malloc(16);
    /* s on the stack; the string literal in .rodata */
    char *s = "hello";
}
```

#### <a id="sec-4-what-happens-before-main-runs"></a>4. What happens before main() runs

The reset handler in the startup file does the work that makes C variables behave as you expect:

- Loads the stack pointer from the first word of the vector table.
- Copies the initial values of `.data` from flash into RAM.
- Zeroes `.bss`.
- Calls `SystemInit()` (clock setup) and the C library/static-constructor initialization.
- Calls `main()`.

That is why globals are guaranteed to start at zero, while ordinary local variables contain indeterminate garbage until you initialize them. Also note that a non-zero initialized global costs both flash (to store the initial value) and RAM.

#### <a id="sec-5-the-stack"></a>5. The stack

- Every function call pushes a frame (locals, saved registers, return address). The stack grows downward on ARM Cortex-M.
- Interrupts also use the stack, and in an RTOS each task has its own stack of fixed size.
- The size is set in the linker script or RTOS configuration. There is no hardware guard by default: a **stack overflow silently overwrites** whatever lies below it (heap, `.bss`, `.data`).
- Avoid large local arrays, deep call chains and recursion. Never return a pointer to a local variable.
- Detect problems with stack painting/watermarks, the MPU (if available), `-fstack-usage`, `-Wstack-usage=` and RTOS stack-overflow hooks.

#### <a id="sec-6-the-heap"></a>6. The heap

- `malloc()`/`free()` use the heap. In firmware they bring fragmentation, non-deterministic timing, allocation failure (`NULL`, which you must check), and leaks with no OS to clean up.
- Safety-oriented and automotive guidelines (such as MISRA C) restrict or forbid dynamic memory allocation after initialization.
- Prefer static allocation and fixed-size buffers or memory pools. If you must allocate, do it once at startup.

#### <a id="sec-7-code-and-flash"></a>7. Code and flash

- Code executes directly from flash. `const` data normally lives in flash too, which saves RAM, though `const` alone does not guarantee placement.
- You cannot write to flash with a normal assignment. Writing requires an erase/program sequence through the flash controller (limited erase cycles).
- Use `section` attributes or the linker script to place specific data (for example calibration data or a bootloader) in a chosen region.

#### <a id="sec-8-how-to-inspect-memory-usage"></a>8. How to inspect memory usage

```
arm-none-eabi-size firmware.elf
   text    data     bss     dec     hex filename
  18432     120    2056   20608    5080 firmware.elf
```

Flash used is about `text + data`, and static RAM used is `data + bss` (heap and stack come on top of that). The linker map file (`.map`) shows the address and size of every symbol, `arm-none-eabi-nm --size-sort` lists the largest ones, and the debugger’s memory view lets you see the actual contents and the current stack pointer.

| Storage | Lives in |
|---|---|
| Local, non-static variable | Stack (or a register) |
| Global or static, non-zero initializer | `.data` (RAM, init value in flash) |
| Global or static, zero or no initializer | `.bss` (RAM) |
| `const` global, string literal | `.rodata` (flash, normally) |
| `malloc()` result | Heap |
| Function code | `.text` (flash) |

## <a id="sec-build-practice"></a>Build / Practice

These tasks target the NUCLEO-F446RE (STM32F446RE). Work in two stages: the pure-logic pieces (bit helpers, ring buffer) are first tested on your PC with `gcc` and `assert`, and then everything runs on the board. Suggested order: bit helpers, GPIO abstraction on the board, ring buffer, with the warnings task applied throughout. Use STM32CubeIDE (arm-none-eabi-gcc plus ST-LINK debugging) or an equivalent toolchain, and keep your own code in its own files, separate from generated and vendor code. Reference documents: RM0390 (STM32F446 reference manual), the STM32F446 datasheet, and UM1724 (Nucleo-64 user manual).

### <a id="sec-1-bit-manipulation-helpers"></a>1. Bit-manipulation helpers

**Goal:** a small reusable header for working on individual bits and multi-bit fields of a `uint32_t`. You will reuse it in the GPIO and UART tasks.

**Requirements:**

- Set, clear, toggle and test a single bit. ✅
- Write and read a multi-bit field, given its mask and position.✅
- Use unsigned constants, parenthesize macro arguments, and decide between macros and `static inline` functions. Be ready to justify the choice.
    - Small `static inline` functions are better because easier to debug (you can put breakpoints in them) and there is type checking (compiler can easily detect if you passed the wrong type of argument) ✅

**Verify with host tests (PC) that cover:**

- Bit 0 and bit 31. ✅
- A field at the top of the register. ✅
- A value too large for its field, which must not spill into neighbouring bits. ✅
- Setting a bit that is already set, and clearing one that is already clear. ✅

### <a id="sec-2-register-style-gpio-abstraction-on-the-board"></a>2. Register-style GPIO abstraction (on the board)

**Goal:** drive the board’s LED and read its button through your own GPIO register struct, using masks and shifts only. No HAL calls and no bit fields. The green LED LD2 is on PA5 (output) and the user button B1 is on PC13 (input); confirm both, and the button’s active level, in UM1724.

**Requirements:**

- Define your own `volatile` register struct for a GPIO port from the register map in RM0390. Every register up to and including the set/reset register must be present at its documented offset, even the ones you don’t use. ✅
- Create pointers to GPIOA and GPIOC from their base addresses (found in RM0390 or the CMSIS device header). ✅
- Enable the GPIO port clocks yourself through the RCC. Work out what happens if you don’t, and confirm it in the debugger. ✅
- Model the mode register as 2 bits per pin (pin `n` at bits `2n+1:2n`), with named values for input, output, alternate function and analog. ✅
- Provide functions to set a pin’s mode, write a level, toggle and read a pin. Take the port as a pointer, and use `const` where the function only reads. ✅
- Write single output pins through the set/reset register instead of read-modify-write on the output data register, and explain why in a comment. ✅
- Handle an invalid pin number deliberately, for example by returning a status enum. ✅
- Name every mask and position. No magic numbers. ✅

**Verify:**

- Blink LD2 using only your API, and make B1 change the LED’s behavior.
- In the debugger’s peripheral register view, check that the mode and output bits change as expected and that no other pin’s field changes.
- Cross-check your struct against the vendor’s `GPIO_TypeDef` with `offsetof` and `_Static_assert` on each member.
- Optional: compare the disassembly of `ODR |= ...` with a set/reset register write.

Notes:

- Useful pages in RM0390 (STM32F446 reference manual): pages **58** (base addresses), **142** (clock enable), **185–187** (register details) and **191–192** (the map you check your struct against).

### <a id="sec-3-uart-ring-buffer-on-the-board"></a>3. UART ring buffer (on the board) ✅

**Goal:** receive characters from your PC through the board’s ST-LINK virtual COM port (USART2 on PA2/PA3), buffer them in an interrupt-fed ring buffer, and echo them back from the main loop. Write the ring buffer from scratch: if you look something up, close it and rewrite from what you understood.

**Ring buffer requirements:**

- A struct holding the storage array and the indices. No `malloc`.
- A power-of-two size with mask-based wrap, and a compile-time check that the size is a power of two.
- Functions to initialize, put a byte, get a byte, and report how many bytes are stored, whether it is empty and whether it is full. `put` and `get` return a status.
- Choose how you distinguish full from empty (one slot kept free, a count, or free-running indices) and write down the trade-off of your choice.
- Choose what happens when the buffer is full (reject the new byte or overwrite the oldest), document it, and count dropped bytes in a counter.
- Decide which variables need `volatile`, which side writes which index, and why this works without disabling interrupts when there is one producer and one consumer.

**Board requirements:**

- Enable the USART2 receive interrupt. You may use CubeMX/HAL to configure the clocks and USART2 if you want to focus on the buffer, but the ring buffer and the interrupt handler logic must be your own. Stretch: configure USART2 directly through its registers using your bit helpers.
- The handler reads the received byte and puts it in the buffer. Keep it short and non-blocking, and clear the receive and overrun conditions the way RM0390 specifies for this peripheral.
- The main loop gets bytes from the buffer and echoes them back (a blocking transmit is fine).

**Verify:**

- Host tests: getting from an empty buffer fails cleanly; filling to capacity and draining preserves FIFO order; wrapping around many times; the overflow behavior you chose; a randomized comparison against a simple reference model.
- On the board: open the COM port in a terminal program (PuTTY or Tera Term) and check that typed characters are echoed.
- Paste text longer than the buffer while the main loop is deliberately slowed (for example with a delay). Confirm the overflow behavior you documented and the drop counter, and watch `head` and `tail` change in the debugger’s live expressions.
- Explain in your own words why no interrupt masking is needed here, and what would change with two producers.

### <a id="sec-4-warnings-clean-build"></a>4. Warnings-clean build ✅

**Goal:** compile your own code with strict warnings and understand each one rather than silencing it.

**Requirements:**

- Build with `-Wall -Wextra -Wconversion -Wsign-conversion -Wshadow -Wpedantic`, and add `-Werror` once the build is clean. In CubeIDE these go in the project’s compiler settings. ✅
- Apply the strict flags to your own modules. Expect noise from generated and vendor code; don’t edit it. ✅
- Fix each warning at its cause. Don’t just add a cast to make it disappear. ✅
- Keep a short log of three to five warnings you hit: what the warning said, why it happened, and how you fixed it. ✅
- Run the host tests with `-fsanitize=address,undefined` if your toolchain supports it (Linux or WSL) to catch out-of-bounds accesses, signed overflow and bad shifts. Sanitizers don’t run on the board.
    - Not done: no Linux distribution in WSL and no PC C compiler. See the log.

Log, flags per file and notes: [warnings_log.md](warnings_log.md).

## <a id="sec-build-practice-new-concepts"></a>Build / Practice: New Concepts

Use this section to record new things you run into while working on the Build / Practice tasks. Add one Heading 2 per concept so it appears in the Navigation Pane. For each concept, a useful structure is: what it is, where you met it, why it matters, and open questions.

### <a id="sec-board-support-package-bsp-and-bsp-drivers"></a>Board support package (BSP) and BSP drivers

#### <a id="sec-what-a-bsp-is"></a>What a BSP is

A board support package (BSP) is the code that adapts software to one specific board. The same MCU can sit on many boards with different LEDs, buttons, sensors and pin wiring, and the BSP holds the board-specific knowledge: which pin the LED is on, which UART goes to the USB connector, how the external flash is wired. The term is used with different scope depending on context:

- **Embedded Linux and RTOS vendors:** the whole bring-up package for a board, including the bootloader, startup code, clock and memory setup, and the drivers.
- **STM32 ecosystem:** usually the smaller layer in the Cube firmware packages for a board (for the F4 family, STM32CubeF4), with files such as `stm32f4xx_nucleo.c` and `.h` for Nucleo boards.

#### <a id="sec-bsp-drivers"></a>BSP drivers

BSP drivers are the drivers inside a BSP, written for the **components on the board** and not for the MCU’s own peripherals. Typical examples are an LED, a user button, an LCD, an accelerometer or an SD card slot. They give you a board-level API with no pin or register details:

```c
BSP_LED_Init(LED2);
BSP_LED_Toggle(LED2);
BSP_PB_Init(BUTTON_USER, BUTTON_MODE_GPIO);
```

You don’t need to know that the LED is on PA5. Inside, the BSP calls the HAL (for example `HAL_GPIO_WritePin(...)`), and the HAL uses the MCU registers.

#### <a id="sec-where-it-sits-in-the-software-stack"></a>Where it sits in the software stack

```
Application
   |
BSP drivers   (board level: LED2, button, a sensor on this board)
   |
HAL / LL      (MCU peripherals: GPIO, USART, SPI)
   |
CMSIS         (register definitions, core access)
   |
Hardware registers
```

- **Component drivers** drive a specific chip, such as an accelerometer or an LCD controller, independent of the board. A BSP driver often wraps one of them.
- **HAL** is tied to the MCU family, while a BSP is tied to the board.

#### <a id="sec-why-it-matters"></a>Why it matters

- **Portability:** if the LED moves to another pin on a new board revision, only the BSP changes and the application stays the same.
- **Reuse:** the same application can run on different boards by swapping the BSP.
- **Fast bring-up:** vendor examples work on the board right away.

#### <a id="sec-relation-to-the-gpio-task"></a>Relation to the GPIO task

The GPIO task builds a tiny version of the lower layers yourself: it reaches PA5 and PC13 through your own register struct, without a BSP or HAL. A BSP would hide the same work behind a call like `BSP_LED_Toggle()`. Doing it by hand first shows what those calls do, and you can compare your code with the vendor BSP afterwards.

### <a id="sec-gpio-ports-and-pins"></a>GPIO ports and pins

#### <a id="sec-what-it-is"></a>What it is

A **peripheral** is a block of hardware inside the MCU, separate from the CPU, that does one job: GPIO, UART, timers, ADC and so on. A **GPIO peripheral** (e.g. `GPIOA`) drives and reads the pins of one **GPIO port**, a group of up to 16 pins (port A = PA0–PA15). Driving a pin means setting its voltage when it is an output: about 3.3 V for high and 0 V for low.

A **register** is a small circuit inside a peripheral, 32 bits wide on this MCU. Writing a register changes how the hardware behaves, and reading it reports the hardware’s state. Most registers hold their value the way memory does, but they are part of the peripheral itself, not cells in RAM or flash.

A peripheral’s registers appear at a reserved range of addresses (**memory-mapped**), so code reads and writes them like memory. Some registers configure how the pins behave (MODER, PUPDR, ...), some set or report their levels (ODR, IDR), and BSRR is a command.

![Diagram: each GPIO port is a block of registers at its own base address; GPIOA registers MODER to AFRH at offsets 0x00 to 0x24; pin 5 owns MODER bits 11:10 and ODR bit 5, which control pin PA5 and LED LD2.](Week_1_-_C_for_firmware_completed_media/gpio_ports_pins_registers.png)

- Pin names combine the port letter and the pin number:
    - PA5 is port A, pin 5 (LED LD2)
    - PC13 is port C, pin 13 (button B1)
- Each GPIO peripheral’s registers start at its own base address (RM0390 Table 1, page 58):
    - `GPIOA` at `0x4002 0000`
    - `GPIOC` at `0x4002 0800`
- All ports have the same register layout (section 7.4, and Table 26 on pages 191–192).
- Inside each 32-bit register, the pin number tells you which bits belong to that pin:
    - 1 bit per pin: IDR, ODR, OTYPER (bit n = pin n)
    - 2 bits per pin: MODER, OSPEEDR, PUPDR (bits 2n+1:2n)
    - 4 bits per pin: AFRL (pins 0–7) and AFRH (pins 8–15)
    - BSRR: bits 0–15 set pins 0–15, bits 16–31 reset them
- The 64-pin chip on the Nucleo doesn’t bring every pin of every port out of the package. Check the datasheet pinout before using a pin.
- Not to be confused with a **COM port** (task 3). That’s a serial connection on the PC, unrelated to GPIO ports.

#### <a id="sec-where-you-met-it"></a>Where you met it

- Task 2: “Define your own volatile register struct for a GPIO port”, plus pointers to GPIOA and GPIOC.
- The generated code: `GPIOA` in `MX_GPIO_Init()`, and names like `USART_TX_GPIO_Port` in `main.h`.

#### <a id="sec-why-it-matters-2"></a>Why it matters

- One struct type describes every port, because they all have the same layout. Only the base address changes, so `GPIOA` and `GPIOC` are the same struct type at different addresses.
- That’s why the task’s GPIO functions take the port as a pointer and the pin as a number: the port pointer picks the register block, and the pin picks the bits inside each register.

#### <a id="sec-making-a-port-pointer-visible-to-other-files"></a>Making a port pointer visible to other files

Two common ways make a constant pointer such as `GPIOA_port` usable from other files. The key difference: the first creates exactly one object, the second creates no object at all.

##### <a id="sec-way-1-extern-declaration-in-the-header-definition-in-the-c"></a>Way 1: extern declaration in the header, definition in the .c

```c
/* gpio_custom.h: declaration ("it exists somewhere") */
extern GPIO_port * const GPIOA_port;

/* gpio_custom.c: definition ("here it is"), exactly once */
GPIO_port * const GPIOA_port = (GPIO_port *)GPIOA_ADDR;
```

**How it works:**

- `extern` tells the compiler: this object exists, but another file creates it. Any file that includes the header can use `GPIOA_port`, and the compiler leaves a reference for the linker to fill in.
- The definition in `gpio_custom.c` creates the one real object, a 4-byte pointer stored in flash (because it’s `const`) that holds `0x40020000`. The linker then connects every reference to it.

**Why `static` doesn’t fit on the definition:** `static` at file scope means private to this file (internal linkage). The linker would then refuse to connect other files’ references to it, and every caller would fail with an “undefined symbol GPIOA_port” error. `static` and `extern` express opposite intentions.

**Pros:**

- The addresses stay private in the `.c`.
- There’s a real object with a name, so you can watch `GPIOA_port` in the debugger.

**Cons:**

- When compiling another file, the compiler doesn’t know the pointer’s value. Every access first loads the pointer from flash, then accesses the register. That’s one extra instruction per access, and usually irrelevant.

##### <a id="sec-way-2-a-macro-in-the-header"></a>Way 2: a macro in the header

```c
/* gpio_custom.h */
#define GPIOA_ADDR  0x40020000u
#define GPIOA_PORT  ((GPIO_port *)GPIOA_ADDR)
```

**How it works:**

- There’s no object at all. Before compiling, the preprocessor replaces every `GPIOA_PORT` with `((GPIO_port *)0x40020000u)`.
- So `GPIOA_PORT->ODR` becomes “the `ODR` member of a `GPIO_port` at address `0x40020000`”. The compiler knows the address directly and builds it into the instruction, with no pointer to load first.

**Can the addresses stay private? No.** The macro expands inside the caller’s file, so whatever it uses (here `GPIOA_ADDR`) must be visible there too, which means it has to be in the header. Writing the number straight into the macro would make it a magic number in a public header.

**Pros:**

- No object, and no extra load: the fastest and smallest code.
- The result is a constant, so it can be used where only constants are allowed.
- This is exactly what ST’s CMSIS header does: `#define GPIOA ((GPIO_TypeDef *) GPIOA_BASE)`.

**Cons:**

- The addresses are public.
- There’s no symbol for the debugger. You can’t put `GPIOA_PORT` in a Watch window, but `*(GPIO_port *)0x40020000` works.
- It has the usual macro rules: parenthesize the whole expression, and use uppercase names so readers know it’s a macro.

##### <a id="sec-side-by-side"></a>Side by side

|  | extern + definition | Macro |
|---|---|---|
| **Objects created** | exactly one, in flash | none |
| **Addresses** | private in the `.c` | public in the `.h` |
| **Each register access** | load the pointer, then the register | register directly |
| **Visible in the debugger** | yes, by name | no, use the address |
| **Typical use** | your own modules | vendor device headers (CMSIS) |

##### <a id="sec-a-third-way-youll-see-and-why-its-weaker"></a>A third way you’ll see, and why it’s weaker

```c
/* in the header */
static GPIO_port * const GPIOA_port = (GPIO_port *)0x40020000u;
```

This also works. Each file that includes the header gets its own private copy, and because it’s `static`, the copies don’t collide at link time. Compilers usually optimize the copies away. But it mixes the two ideas: the addresses are public, as with the macro, and the objects may still be duplicated in every file. Most projects pick one of the two main ways instead.

### <a id="sec-rcc-reset-and-clock-control"></a>RCC (reset and clock control)

#### <a id="sec-what-it-is-2"></a>What it is

- RCC is the peripheral that manages the chip’s **clocks and resets** (RM0390 chapter 6).
- It chooses the clock source and sets the system clock and bus speeds. The source can be:
    - the internal 16 MHz oscillator (HSI)
    - an external crystal (HSE)
    - the PLL, a circuit that multiplies a clock
- In this project, `SystemClock_Config()` uses RCC to run the CPU at 84 MHz.
- It has an **enable bit for each peripheral’s clock**. After a reset, most peripheral clocks are off to save power, and a peripheral can only be used once its clock is on.
- It also has:
    - a **reset bit for each peripheral**, which puts that peripheral’s registers back to their reset values
    - flags that record what caused the last reset
- GPIO ports sit on the AHB1 bus, so their clock enable bits are in **RCC_AHB1ENR** (section 6.3.10, page 142), one bit per port. RCC’s full register map is Table 21 (pages 170–173).

#### <a id="sec-where-you-met-it-2"></a>Where you met it

- `SystemClock_Config()`, and the `__HAL_RCC_GPIOx_CLK_ENABLE()` calls in `MX_GPIO_Init()`.
- Task 2: “Enable the GPIO port clocks yourself through the RCC. Work out what happens if you don’t.”

#### <a id="sec-why-it-matters-3"></a>Why it matters

- Forgetting to enable a peripheral’s clock is one of the most common reasons a peripheral “does nothing”: writes to its registers are silently lost. See *The clock experiment* below.
- After setting an enable bit, ST’s HAL reads the register back once. This gives the clock time to start before the peripheral is used. Do the same in your own code.
- `MX_GPIO_Init()` already turns on the clocks for ports A, B, C and H. To see the effect of a missing clock, run the experiment before it, e.g. in `USER CODE BEGIN Init` or `USER CODE BEGIN SysInit`.

#### <a id="sec-the-clock-experiment-task-2"></a>The clock experiment (task 2)

**Setup.** `try_without_enabling_clock()` runs in `USER CODE BEGIN Init`, after `HAL_Init()`, which only turns on the SYSCFG and PWR clocks, so the GPIOA clock is still off. It does three steps on PA5’s MODER field only (`write_bits` with `MODER_MASK(5)` / `MODER_POS(5)`), storing each read in a `volatile` global for the Watch window:

1. Clock off: write `Mode_Output` to PA5, then read `MODER` into `moder_clock_off`.
2. `GPIOA_enable_clock()`, then read `MODER` into `moder_after_enable`.
3. Clock on: write `Mode_Output` to PA5 again, then read `MODER` into `moder_clock_on`.

The board target was set to -O0 so the breakpoints land on lines 55, 58, 62 and 64 of `gpio_custom.c`.

**Predictions** (made before running it). All four turned out correct:

- With the clock off, the read-back of MODER gives… *the reset value.*
- The System Viewer shows… *the reset value from RM0390:* `0xA800 0000` *for GPIOA.*
- After enabling the clock, does the write made while it was off show up? *No.*
- With the clock on, does the write work? *Yes.*

**Observations:**

| Breakpoint | RCC → AHB1ENR | GPIOA → MODER (System Viewer) | Watch |
|---|---|---|---|
| line 55 | `0x00000000` | `0xA8000000` | — |
| line 58 | `0x00000000` | `0xA8000000` | `moder_clock_off = 0xA8000000` |
| line 62 | `0x00000001` | `0xA8000000` | `moder_after_enable = 0xA8000000` |
| line 64 | `0x00000001` | `0xA8000400` | `moder_clock_on = 0xA8000400` |

**What the results show:**

- **The clock really was off at first.** AHB1ENR was 0 until `GPIOA_enable_clock()` set bit 0 (GPIOAEN). Bit 2 (GPIOC) stayed 0 because only port A was enabled.
- **The clock-off write had no effect.** MODER kept its reset value, with PA5’s field (bits 11:10) still `00`.
- **The write was discarded, not just hidden.** After the clock was enabled, MODER still showed the reset value. If the write had been stored but was unreadable while the clock was off, it would have appeared now.
- **With the clock on, the write worked.** `0x400` is bit 10, so PA5’s field became `01` (output). The top byte `0xA8` (PA13–PA15, the debug pins) didn’t change, so `write_bits` changed only PA5’s field.
- **The System Viewer matched the Watch values** at every breakpoint.

**Conclusion.** Without its clock, the GPIO peripheral can’t change state, so writes to its registers are silently lost: no error, no fault, nothing in the debugger to warn you. On this board, reads with the clock off still returned the register’s current (reset) value, which makes the bug harder to spot: the code reads back something sensible, but the write never happened. Other peripherals or chips may return 0 instead, so don’t rely on reads with the clock off. The rule: **enable the clock first, then use the peripheral.**

### <a id="sec-register-reset-values"></a>Register reset values

#### <a id="sec-what-it-is-3"></a>What it is

- A register’s **reset value** is what it contains right after a reset (power-up, the reset button, a watchdog reset, etc.), before any code has written to it.
- RM0390 gives it in two places:
    - a “Reset value:” line under each register’s description (section 7.4 for GPIO)
    - the reset value rows of the register map (Table 26, pages 191–192)
- It can differ between ports. For MODER (page 185):
    - port A: `0xA800 0000`. PA13, PA14 and PA15 start in alternate-function mode because they’re debug pins.
    - port B: `0x0000 0280`. PB3 and PB4 start in alternate-function mode, also for debugging.
    - other ports: `0x0000 0000`, so every pin starts as an input.
- An `X` in a reset value means the bit isn’t fixed. For example, IDR reads the actual pin levels, so its reset value is `0x0000 XXXX` (page 187).

#### <a id="sec-where-you-met-it-3"></a>Where you met it

- Table 26 in RM0390, while checking the GPIO register map for task 2.

#### <a id="sec-why-it-matters-4"></a>Why it matters

- It tells you the state your code starts from. After reset, PA5 is an input, so your code must make it an output before the LED can light.
- It shows why you must change only your own pin’s bits. PA13 and PA14 carry the debugger connection (SWD). Writing a whole new value to the register, e.g. `GPIOA->MODER = 0x400;` to make PA5 an output, also turns those pins back into inputs, and the debugger loses the board. Change only your pin’s field, the way `write_bits` does.
- In the debugger’s register view, comparing against the reset values shows exactly which bits your code changed. The task asks you to confirm that no other pin’s field changes.

### <a id="sec-button-bounce-and-the-loop-period"></a>Button bounce and the loop period

#### <a id="sec-what-it-is-4"></a>What it is

- A button’s contacts **bounce**: they make and break for a short time, often less than a few ms, before settling. Code that reads the button fast enough sees one press as several.
- **Debouncing** means making sure one physical press counts once. The simplest way is to leave more time between two readings than the bounce lasts.

#### <a id="sec-where-you-met-it-4"></a>Where you met it

- Task 2, making B1 start and stop the LED’s blinking. `LOOP_PERIOD_MS` in `main.c` sets how often the main loop reads the button.

#### <a id="sec-choosing-the-loop-period"></a>Choosing the loop period

The period must be **longer than the bounce but shorter than a real press**:

- **Too short** (e.g. 1 ms): several readings can land inside one bounce, so one press can count twice.
- **Too long** (e.g. 500 ms): quick taps (roughly 50 ms or more) are missed, the button feels slow, and the blink timing gets less accurate, because the elapsed time is only checked once per pass.
- **10 ms** sits between the two. At most one reading lands inside a bounce shorter than 10 ms. Whether it sees “pressed” or “released”, the press counts once, at worst one pass later. Each LED toggle is at most about 10 ms late (2% of 500 ms).

**Limits:** 10 ms is based on typical buttons, not measured on this board. If a bounce lasts longer, double counts return. Either raise the period to 20 ms, or accept a change only after several matching readings in a row, which is sturdier because it no longer depends on the loop period alone.

### <a id="sec-my-notes"></a>My notes

- Basic project demo: [Getting started with Start From Board - stm32mcu](https://wiki.st.com/stm32mcu/wiki/Getting_started_with_Start_from_board)
- Put header files in Core/Inc, next to main.h
- Include path of the Keil uVision (MDK-ARM) project is in the uvprojx file and lists ../Core/Inc so a header created in that directory works right away with a plain “include” instruction in a file.
- Usual project layout:

```
Core/
├── Inc/
│   ├── main.h            (generated)
│   ├── my_driver.h       ← your headers
└── Src/
    ├── main.c            (generated)
    ├── my_driver.c       ← your matching .c files
```

- CubeMX does not delete user-created files. It only rewrites the files it generates.
- Use include guards so a header can be included more than once without errors:

```c
#ifndef MY_DRIVER_H 
#define MY_DRIVER_H

#include "main.h"   // gives you the HAL types and pin names

void MyDriver_Init(void);

#endif /* MY_DRIVER_H */
```

- Conventional naming rule for header and source files: lowercase with underscores (snake_case)

##### <a id="sec-creating-a-pair-of-files"></a>Creating a pair of files

- In the **Project** window, right-click the `Application/User/Core` group and choose **Add New Item to Group ‘Application/User/Core’…**
- For the source file:
    - Pick **C File (.c)** and type the name, e.g. `my_driver`.
    - Set **Location** to `..\Core\Src`. The default is `MDK-ARM`, the project folder, which is the trap.
    - Click **Add**.
- Repeat for the header:
    - Pick **Header File (.h)**, same name.
    - Set **Location** to `..\Core\Inc`.
    - Click **Add**.
- You don’t have to add the header to the group, because the include path already finds it. Having it in the tree just lets you open it with a double-click. It isn’t compiled on its own, so there’s no harm.
- If you’ve already created a file somewhere else (in VS Code, say), right-click the group, choose **Add Existing Files to Group…**, and pick it.

##### <a id="sec-unit-testing-a-module-in-the-keil-simulator"></a>Unit-testing a module in the Keil simulator

Pure-logic code (no HAL calls, no hardware registers) can be tested without the board. Use µVision’s simulator and a second target in the same project.

1. **Keep the module independent of the hardware.** Its header includes only what it needs, e.g. `<stdint.h>`. Unlike the driver header above, it does not include `main.h`.
2. **Create the target:** Project → Manage → Project Items… → Project Targets → New → `Tests`. It copies the settings of the current target.
3. **Create the group:** in the same dialog, Groups → New → `Tests` → OK.
4. **Create the test file in the `Tests` group** the same way as in “Creating a pair of files”, but with Location `..\Tests`, a separate folder outside the generated `Core/`. Example name: `test_<module>.c`.
5. **Write the test file.** It has its own `main()`.
    - The simulator has no console, so store the results in `volatile` global variables: `g_tests_run`, `g_tests_failed`, `g_fail_line`, `g_fail_actual`, `g_fail_expected`, `g_done`.
    - End `main()` with `while (1) {}`.
6. **Choose which files each target builds.** Pick the target in the toolbar drop-down, then right-click a group → Options for Group → untick **Include in Target Build**.
    - Board target: exclude the `Tests` group.
    - Tests target: exclude `Application/User/Core`, `Drivers/BSP/…` and `Drivers/STM32F4xx_HAL_Driver`. Keep the startup file, `system_stm32f4xx.c` and `Tests`.
7. **Options for Target ‘Tests’:**
    - Debug tab → tick **Use Simulator**.
    - C/C++ (AC6) tab → **Optimization: -O0**.
    - Output tab → Name of Executable `Tests`, and Select Folder for Objects → a new folder `MDK-ARM\Tests\`. Do the same for the Listing tab. Otherwise both targets overwrite the same `.axf` file.
8. **Run:** F7 → Ctrl+F5 → F5 → Stop, then read the `g_*` variables in Watch 1. A pass is `g_done = 1` and `g_tests_failed = 0`.
9. **Check that the tests can fail:** break one helper on purpose, rebuild, confirm a test fails, then undo the change.
10. **Back to the board:** select the board target in the drop-down before building or flashing.

##### <a id="sec-debugging-in-keil-things-to-remember"></a>Debugging in Keil: things to remember

- **Keys:**
    - F7 build
    - Ctrl+F5 start/stop debug session
    - F5 run
    - F9 breakpoint on/off
    - F10 step over
    - F11 step into
    - Ctrl+F11 step out
- **Ctrl+F5 does not rebuild.** Always press F7 after any edit, before starting a debug session. Otherwise you debug the old program and the line numbers no longer match the source. The `Load "…axf"` line in the Command window shows which file was loaded.
- **Use -O0 while debugging.** At higher optimization levels (this project’s default is -O3), the compiler inlines code and works some results out in advance, so some lines produce no instructions. Then:
    - breakpoints can’t be set (Command window: `error 35: undefined line number`)
    - stepping jumps around
    - variables show “not in scope”
- **Breakpoints only work on lines with code.** Those lines have a dark grey block in the left margin. Blank lines, comments and declarations can’t hold a breakpoint.
- **Watch window** (View → Watch Windows → Watch 1):
    - Add variables or whole expressions, e.g. `actual ^ expected` shows which bits differ.
    - Right-click → **Hexadecimal Display** to read bit patterns.
- **Call Stack + Locals window:** shows which function called the current one and the values of local variables. Double-click a caller to jump to the line that made the call.
- **Memory window** (View → Memory Windows → Memory 1): type an address or `&variable`. Values are stored little-endian, so the lowest byte comes first.
- **Check the Command window after starting a session.** Load errors and breakpoint errors appear there, not in a pop-up.
- **When a test fails,** work the example out by hand in binary. That tells you whether the code is wrong or the test’s expected value is.

##### <a id="sec-the-system-viewer"></a>The System Viewer

The System Viewer is a window in Keil µVision that shows the MCU’s peripheral registers by name, broken down into their individual bit fields, while you’re debugging.

- **Where to find it:** during a debug session (Ctrl+F5), View → System Viewer, or the System Viewer button in the debug toolbar. You get a menu of the chip’s peripherals (GPIO → GPIOA, RCC, USART → USART2, …). Each one opens a window listing that peripheral’s registers. Expand a register to see its fields: for `AHB1ENR` that’s GPIOAEN, GPIOBEN, … with their current values.
- **Where the register names come from: the SVD file.** Keil doesn’t hard-code any chip’s registers. It reads them from an SVD file (System View Description). This is an XML file, written by the chip vendor in a standard Arm format (CMSIS-SVD), that lists every peripheral, register, address offset, bit field, access type and reset value. For this chip, the device pack points Keil to:

```
C:\Users\jado2\AppData\Local\Arm\Packs\Keil\STM32F4xx_DFP\3.0.0\CMSIS\SVD\STM32F446.svd
```

Its entry for `AHB1ENR` looks like this, the same information as in RM0390, in a form a tool can read:

```xml
<name>AHB1ENR</name>
<description>AHB1 peripheral clock register</description>
<addressOffset>0x30</addressOffset>
```

- **Where the values come from: the debug probe.** The values come from the real hardware:
    - When the CPU is halted (at a breakpoint, or after Stop), Keil asks the ST-LINK to read each register’s address over the debug connection (SWD).
    - Keil then decodes the raw 32-bit values into fields using the SVD file.
    - So it’s the same as typing the address into the Memory window, just with names and fields instead of raw words.
- **Things to know when using it:**
    - **Values update when the CPU stops.** While the program runs, the window can show stale values. View → Periodic Window Update refreshes it while running.
    - **You can edit values.** Clicking a field and changing it writes straight to the hardware register. That’s useful for experiments, and easy to do by accident.
    - **Looking can change things.** For most registers a read is harmless. But some registers react to being read: on a UART, reading the data register clears the “byte received” flag. When the debugger reads such a register to display it, it can disturb the peripheral. Keep this in mind for task 3: if bytes go missing while the USART window is open, the debugger may be the cause.
    - **It only shows what the hardware returns.** For the clock experiment, compare what the System Viewer shows for GPIOA with the clock off and with it on. What the debugger can (or can’t) read back is part of what you’re investigating.
    - **The SVD file can be wrong, and the reference manual has the final word.** For example, `STM32F446.svd` gives AHB1ENR a reset value of `0x00100000`, while RM0390 (page 143) says `0x0000 0000`. Bit 20 is a leftover from older STM32F4 chips. If the System Viewer and RM0390 ever disagree, trust RM0390.
    - **In the simulator** the System Viewer still lists the registers (from the SVD file), but the simulator doesn’t model the STM32’s peripherals, so the values don’t reflect real behavior. Peripheral experiments need the board.
- **Compared with the Memory window:** the Memory window shows raw bytes at any address, with no names. The System Viewer shows only the documented peripheral registers, with names and fields. Both read the same hardware.

## <a id="sec-debug-think-like-an-engineer"></a>Debug / Think like an engineer

- Introduce one bug intentionally: wrong mask, off-by-one buffer index, or signed/unsigned comparison.
- Use the debugger to inspect memory rather than relying only on `printf`.

## <a id="sec-done-when"></a>Done when

- You can explain every pointer and array operation in your code.
- You can write and test a ring buffer without copying a tutorial.
- You can explain when `volatile` is appropriate and when it is not.
- Your project builds cleanly with strong compiler warnings.
