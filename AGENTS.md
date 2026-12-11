---
name: neutron-agents
description: Project rules for the Neutron
---

# Neutron

Skills live in `.agents/skills/`. For any code write, review, or refactor, follow `coding-skills`.

## 1. Common code: ask first

Platform-specific code (QEMU, Rockchip, and this tree's board/boot wrappers) may be edited for the task.

Anything else is **common** (shared kernel, generic drivers, GN/`build/`, products, `third_party/`, TF-A outside qemu/rockchip `plat`). Ask permission before changing it. Do not start the edit while waiting.

## 2. Comments

New or non-obvious code gets a comment:

```
[YYYYMMDD] purpose. Why this is necessary.
```

Use the date of the edit. Example: `[20261211] Map UART2 as console. Board has no other stdout.`

Do not comment the obvious. Do not rewrite unrelated comments.

## 3. Compile and verify: user

Do not compile, flash, boot, or run tests. After edits, give a short hint of what the user can run, then stop.

Typical hints:

```sh
make -j                              # Fuchsia image
make lk platform=qemu                # LK → out/lk/qemu/
make lk platform=rk3566              # LK → out/lk/rk3566/
make qemu                            # emulator boot
```

## 4. Docs under `proton/reference/`

Markdown there uses a box-drawing diagram (architecture, workflow, timeframe) plus brief text. No long prose.

## 5. Coding skill + compatibility

Follow `coding-skills`. General-purpose code must stay compatible with existing callers and with both QEMU and Rockchip. Do not silently break the other platform, ABI, or call sites.

## 6. Large token spend: ask

If the task looks expensive (wide tree walk, many files, long rewrite, big research), stop and ask before spending it.
