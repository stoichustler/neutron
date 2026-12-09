# DEBUG Handbook


## Disassembly

Resolve a PC/LR from a Neutron (Zircon/LK) kernel crash against a matching ELF.

### Tools

Use the AArch64 binutils:

```sh
aarch64-linux-gnu-addr2line
aarch64-linux-gnu-nm
aarch64-linux-gnu-objdump
aarch64-linux-gnu-readelf
```

Confirm the ELF is the right one and has debug info:

```sh
file xxxx.elf
# ELF 64-bit LSB executable, ARM aarch64, … with debug_info, not stripped

readelf -h xxxx.elf | grep -E 'Entry|Machine'
readelf -l xxxx.elf   # LOAD VirtAddr = KERNEL_BASE
```

### Address → function / source

```sh
ELF=xxxx.elf

aarch64-linux-gnu-addr2line -e "$ELF" -f -C -i -p -a \
  0xffffffff00003250 \
  0xffffffff00003264 \
  0xffffffff0003a108 \
  0xffffffff0003a238
```

| Flag | Meaning |
|------|---------|
| `-e` | ELF path |
| `-f` | function name |
| `-C` | C++ demangle |
| `-i` | expand inlines |
| `-p` | pretty, one line |
| `-a` | print the address first |

Example:

```text
0xffffffff00003250: arm64_read_percpu_u32(unsigned long)
 (inlined by) arch_curr_cpu_num()
 (inlined by) arch_idle_thread_routine at …/arch.cpp:342

0xffffffff0003a108: is_snapshot_mode(ktrace_ringbuf_hdr*)
 (inlined by) ktrace_buf_len(ktrace_ringbuf_hdr*)
 (inlined by) should_alloc_again(…)
 (inlined by) ktrace_alloc_space(unsigned int, bool) at …/ktrace.cpp:330
```

Without `-i` you only see the outermost function. Parse **PC and LR**:
PC is the instruction that was running; LR is the `bl` return site
(the caller).

`?? ??:0` means the address is not in this ELF (wrong binary, truncated
address, or a Linux/guest PC).


### Disassemble the instructions

Slice `.text` from the function entry (or PC ± a window) to the next symbol:

```sh
# idle loop
aarch64-linux-gnu-objdump -d -C \
  --start-address=0xffffffff0000322c \
  --stop-address=0xffffffff0000327c \
  "$ELF"

# ktrace_alloc_space through ktrace_open
aarch64-linux-gnu-objdump -d -C \
  --start-address=0xffffffff0003a0b4 \
  --stop-address=0xffffffff0003a264 \
  "$ELF"
```

`-d` disassembles executable sections; `-C` demangles labels.
`objdump` plants the symbol name at the function entry, e.g.
`<arch_idle_thread_routine>`, `<ktrace_open>`. Match that against
`addr2line` line numbers.

### gdb (optional)

```sh
aarch64-linux-gnu-gdb -q -ex "file $ELF" \
  -ex "set architecture aarch64" \
  -ex "x/20i 0xffffffff0003a108" \
  -ex "info line *0xffffffff0003a108" \
  -ex quit
```

Same mapping: `x/Ni ADDR` for instructions, `info line *ADDR` for source.

---

EVERYDAY'S A HUSTLE
