# Bootstrap

## Workflow (QEMU ARM64)

```text
qemu-system-aarch64
  -kernel qemu-boot-shim.bin
  -initrd  fuchsia.zbi
        │  Linux ARM64 Image
        │  x0 = FDT
        ▼
zircon/kernel/target/arm64/boot-shim/boot-shim.S::_start
        │
        ▼
zircon/kernel/target/arm64/boot-shim/boot-shim.c::boot_shim
        │  FDT → ZBI items, align physboot
        │  x0 = data ZBI, x1 = entry
        ▼
boot-shim.S  br x1
        │  ZBI protocol
        ▼
zircon/kernel/arch/arm64/phys/start.S::_start
        │
        ▼
zircon/kernel/phys/zbi-main.cc::PhysMain
        │
        ▼
zircon/kernel/phys/physboot.cc::ZbiMain
        │  STORAGE_KERNEL → zircon/kernel.zbi
        │  code-patch, PhysHandoff
        ▼
zircon/kernel/lib/arch/arm64/include/lib/arch/zbi-boot.h::ZbiBoot
        │  x0 = PhysHandoff*
        ▼
zircon/kernel/arch/arm64/start.S::_start
        │
        ├─ zircon/kernel/arch/arm64/asm.S::arm64_elX_to_el1
        ├─ zircon/kernel/arch/arm64/image.S::apply_fixups
        └─ zircon/kernel/arch/arm64/boot-mmu.cc::arm64_boot_map
        │  MMU on, PC → KERNEL_BASE
        ▼
zircon/kernel/top/main.cc::lk_main
        │  x0 = handoff_paddr
        ▼
zircon/kernel/top/handoff.cc::HandoffFromPhys
```

---

EVERYDAY'S A HUSTLE
