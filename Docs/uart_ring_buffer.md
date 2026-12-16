# UART ring buffer (Week 1, task 3)

Characters sent by the PC arrive on USART2, an interrupt stores them in a ring buffer, and the main loop echoes them back.

```
PC --COM port--> ST-LINK --PA3--> USART2 --interrupt--> ring buffer --main loop--> USART2 --PA2--> ST-LINK --> PC
                                           (producer)                 (consumer)
```

| File | Role |
|---|---|
| `Core/Inc/ring_buffer.h`, `Core/Src/ring_buffer.c` | The buffer. Pure logic, no hardware. |
| `Core/Inc/usart_custom.h`, `Core/Src/usart_custom.c` | USART2 setup, interrupt handler, read and write functions. |
| `Core/Src/main.c` | Echoes one byte per loop pass. |
| `Tests/test_ring_buffer.c` | Unit tests, run in the Keil simulator. |

## Design choices

### Full or empty: free-running indices

`head` counts every byte ever stored and `tail` every byte ever taken. They are masked only to access the array: `data[head & 63]`.

| | head | tail | head - tail |
|---|---|---|---|
| Empty | 70 | 70 | 0 |
| 3 bytes stored | 73 | 70 | 3 |
| Full | 134 | 70 | 64 |
| Full, after `head` overflowed | `0x00000036` | `0xFFFFFFF6` | 64 |

| Option | For | Against |
|---|---|---|
| **Free-running indices (chosen)** | Uses all 64 slots. Each variable has one writer. | The size must be a power of two. Raw index values are harder to read. |
| One slot kept free | Easy to understand. Each variable has one writer. | Stores 63 bytes, not 64. |
| Separate count | Easiest to read. | Both sides write the count, so interrupts must be masked. |

### When full: reject the new byte

The stored bytes are kept, the new one is lost, and `dropped` goes up by one. Overwriting the oldest byte would make the interrupt move `tail`, which the main loop also writes.

### Which variables are volatile

| Variable | Written by | Read by | Why volatile |
|---|---|---|---|
| `head` | interrupt | both | Main must see new values. |
| `tail` | main loop | both | The handler must see freed slots. |
| `dropped` | interrupt | debugger | So the stored value is always up to date. |
| `data[]` | interrupt | main loop | Keeps the order in `get()`: byte read first, then `tail`. |

`data[]` is the easy one to miss. `volatile` only keeps the order between volatile accesses. With a plain array, the compiler could read the byte in `get()` after moving `tail`. The interrupt can pause the main loop between those two steps, see the slot as free, and overwrite the byte before it is read.

The same order rule applies in `put()`: store the byte, then move `head`. In this project it can't fail, because the main loop can't run in the middle of the interrupt. It matters when the consumer can interrupt the producer, for example in a transmit buffer emptied by an interrupt.

## Why no interrupt masking is needed

1. **One writer per variable.** An update is lost when two sides read, change and write the same variable. That can't happen here.
2. **No half-written index.** An aligned 32-bit load or store is one instruction on Cortex-M4.
3. **The index moves last.** The interrupt can arrive between any two instructions of `ring_buffer_get()`. Until `tail` moves, the slot still counts as used, so the interrupt can't overwrite it.
4. **An old value is harmless.** If main has just read `head` when a byte arrives, it sees one byte too few and finds it on the next pass.

This relies on both sides running on the same CPU core. With two cores, memory barriers would also be needed.

## What changes with two producers

Suppose a second, higher-priority interrupt also calls `ring_buffer_put()`:

1. Producer A reads `head` = 10 and stores its byte in slot 10.
2. Producer B interrupts, also reads 10, overwrites slot 10, and sets `head` = 11.
3. A continues and also sets `head` = 11.

Two bytes came in, one is stored, and `dropped` doesn't show the loss. `volatile` doesn't help, because the problem is the gap between reading and writing `head`. Ways to fix it:

- mask interrupts for the whole of `ring_buffer_put()` (save and restore PRIMASK)
- give both interrupts the same priority, so neither can interrupt the other
- give each producer its own ring buffer

## USART2 details

- **Baud rate:** BRR = 42 000 000 / 115200 = 364.58, rounded to 365. The real rate is 115 068 baud, 0.11% low.
- **Clearing the flags:** reading SR and then DR clears RXNE, ORE, FE and NF. There is no bit to write.
- **ORE is checked as well as RXNE.** If a byte arrives between the SR read and the DR read, ORE stays set with RXNE at 0. Ignoring that case would make the interrupt fire forever.
- **The main loop doesn't use `HAL_Delay()`.** 10 ms is about 115 bytes at 115200 baud, more than the buffer holds.

## Results

### Unit tests (Keil simulator)

132 713 checks, 0 failed. Each of these deliberate bugs made the tests fail:

| Bug | Failed checks |
|---|---|
| `>` instead of `>=` in the full check | 34 682 |
| Wrong mask (31 instead of 63) when storing | 8 264 |
| `dropped` not incremented | 19 881 |
| Full check done with signed integers | 323 |

The last one first passed every test, because the tests only crossed `0xFFFFFFFF`. Signed integers break at `0x7FFFFFFF`, so a test that crosses that value was added. The other three were run just before that addition, when there were 132 320 checks.

### On the board

Sent from a PC script at 115200 8N1. The counters were read from RAM through the ST-LINK.

| Test | Echoed | `head` | `tail` | `dropped` |
|---|---|---|---|---|
| 19 characters, then 2000 and 50 000 random bytes | all, identical | 52 019 | 52 019 | 0 |
| Overflow: 200 bytes (0 to 199) in one burst | 65: bytes 0 to 64 | 65 | 65 | 135 |

There were no overruns and no line errors in either test.

**The overflow test** sets `RUN_OVERFLOW_EXPERIMENT` to 1 in `main.c`, which adds 20 ms after each echoed byte. The burst takes about 17 ms, so main takes only one byte while it arrives. 64 more fill the buffer, and the remaining 200 - 65 = 135 are rejected. The first bytes survive and the last are lost, which is the documented policy.

## Repeating it by hand

1. In PuTTY: Serial, COM5, speed 115200. Type, and each character comes back.
2. For the overflow: set `RUN_OVERFLOW_EXPERIMENT` to 1, build, flash, and paste more than 64 characters. Set it back to 0 afterwards.
3. To watch the indices, add `rx_buffer` to Watch 1 and turn on View → Periodic Window Update.
4. Keep the USART2 window of the System Viewer closed. Reading DR there clears RXNE, so bytes can go missing.

**Not done:** the `-fsanitize=address,undefined` run. It needs gcc or clang on Linux or WSL. The command is in `Tests/test_main.c`.
