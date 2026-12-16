# Warnings-clean build (Week 1, task 4)

All of my own code compiles with strict warnings, and any warning stops the build.

```
-Wall -Wextra -Wconversion -Wsign-conversion -Wshadow -Wpedantic -Werror
```

| File | Where the flags are set in Keil |
|---|---|
| `gpio_custom.c`, `usart_custom.c`, `main.c` | Options for File → C/C++ (AC6) → Misc Controls |
| `ring_buffer.c` | Options for Group `Application/User/Modules` |
| `Tests/*.c` (Tests target) | Options for Group `Tests` |

Generated and vendor code (HAL, CMSIS, `stm32f4xx_it.c`, `stm32f4xx_hal_msp.c`, `system_stm32f4xx.c`) keeps the project's default warning level and is not edited. `main.c` is generated too, but it holds my code in its USER CODE sections, and its generated parts turned out to compile clean, so it gets the strict flags.

**Result:** both targets (`Week1Project` and `Tests`) rebuild with 0 errors and 0 warnings.

## How the warnings were found

The code was already clean when the flags went on, so there was nothing to fix. To see what the flags catch, I put four typical mistakes into my own modules on a throwaway branch, built, fixed each one at its cause, and deleted the branch. With `-Werror`, each warning shows up as `error: ... [-Werror,-Wxxx]`, and the build stops.

## The log

### 1. Signed pin number

- **Mistake:** `set_pin_mode(GPIO_port* const gpio_port, int const pin_number, Mode const mode)`, with `int` instead of `uint32_t`.
- **Warnings:**
  - `gpio_custom.c(47): comparison of integers of different signs: 'const int' and 'unsigned int' [-Wsign-compare]` (from `-Wextra`)
  - `gpio_custom.c(48): implicit conversion changes signedness: 'const int' to 'unsigned int' [-Wsign-conversion]`
- **Why:**
  - `IS_VALID_PIN(n)` is `n < 16u`. When a signed and an unsigned operand meet, C converts the signed one to unsigned, so `-1 < 16u` becomes `4294967295 < 16u`. A negative pin is still rejected, but only through a hidden conversion.
  - `MODER_POS(n)` is `n * 0x2u`, the same silent conversion.
- **Fix:** back to `uint32_t` in both `gpio_custom.h` and `gpio_custom.c`. A pin number can't be negative, so the type should say so. A `(uint32_t)` cast would only have hidden the wrong type.
- **Noticed:** `main.c` calls `set_pin_mode(..., 5u, ...)`, an unsigned constant passed to an `int`, and got no warning. The compiler can see that 5 fits, so it doesn't warn. It warns only when it can't prove a value is safe.

### 2. Binary literal for a mask

- **Mistake:** `#define MODER_MASK(n) 0b11u`
- **Warning:** `gpio_custom.c(48): binary integer literals are a GNU extension [-Wgnu-binary-literal]` (from `-Wpedantic`), once for each place the macro is used.
- **Why:** C11 has no `0b` literals (C23 adds them). armclang accepts them as a GNU extension, and `-Wpedantic` reports anything outside the chosen standard (`-std=c11`).
- **Fix:** `#define MODER_MASK(n) (0x3u << MODER_POS(n))`

### 3. A local that shadows a parameter

- **Mistake:** in `ring_buffer_get(RingBuffer* const rb, uint8_t* const byte)`, an inner block declaring `uint8_t byte;`.
- **Warnings:**
  - `ring_buffer.c(34): declaration shadows a local variable [-Wshadow]`
  - `ring_buffer.c(34): unused variable 'byte' [-Wunused-variable]` (from `-Wall`)
- **Why:** inside the block, `byte` names the new local, not the parameter. A `byte = value;` there would compile and write the local copy, and the caller would never get the byte.
- **Fix:** delete the block. A local that's really needed gets its own name.

### 4. Storing a 32-bit difference in 8 bits

- **Mistake:** `uint8_t difference = head - tail;` in `ring_buffer_count()`.
- **Warnings:**
  - `ring_buffer.c(55): implicit conversion loses integer precision: 'uint32_t' to 'uint8_t' [-Wimplicit-int-conversion]` (part of `-Wconversion`)
  - `ring_buffer.c(55): unused variable 'difference' [-Wunused-variable]`
- **Why:** `head` and `tail` are free-running 32-bit indices, and storing their difference in a `uint8_t` keeps it modulo 256. The count never goes above 64 today, but the compiler can't know that. With a 256-byte buffer, a full buffer would count as 0 and look empty.
- **Fix:** keep the count in `uint32_t`, the type the function returns. A `(uint8_t)` cast would hide the warning and keep the truncation.

### Not caught: a mask that ignores its pin

Mistake 2 also dropped the shift, so `MODER_MASK(n)` no longer depends on `n`. For `set_pin_mode(GPIOA, 5, Mode_Output)`:

- The mask is `0b11`, which covers pin 0's bits.
- The value is `(1u << 10) & 0b11`, which is 0.
- So PA0 is switched to input and PA5 never becomes an output: LD2 stays dark.

None of the six flags reports it, because a macro that ignores its argument is legal. A clean build doesn't mean correct code. Tests and the debugger catch bugs like this.

## Not done: sanitizers

The sheet asks for the host tests to run with `-fsanitize=address,undefined`. That needs gcc or clang on Linux or WSL. WSL is on this PC, but no Linux distribution is installed, and there's no PC C compiler. The unit tests run in the Keil simulator, where sanitizers aren't available. The host build command is in `Tests/test_main.c`.

## Watch out: CubeMX regeneration

The per-file and per-group flags are stored in `MDK-ARM/Week1Project.uvprojx`. Regenerating code in CubeMX can rewrite that file and drop them. After regenerating, check Misc Controls for the files above, and run a full rebuild to see that they still apply.
