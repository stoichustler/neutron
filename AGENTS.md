---
name: neutron-agents
description: Project rules for the Neutron tree (Fuchsia OS port). Follow when editing, building, or reviewing this repository.
---

# Neutron

Fuchsia OS port for RK35XX and QEMU ARM64. Root `Makefile` is the build entry; `proton/` holds Neutron notes.

## Think Before Coding

- State assumptions. If several interpretations exist, present them; do not pick silently.
- Prefer the simpler approach. Push back when a change is overkill.
- If something is unclear, stop and ask.

## Simplicity First

- Minimum code that solves the request. No speculative features, abstractions, or configurability.
- No error handling for impossible cases.
- If 200 lines could be 50, rewrite.

## Surgical Changes

- Touch only what the request requires. Do not "improve" adjacent code, comments, or formatting.
- Match existing style. Mention unrelated dead code; do not delete it unless asked.
- Remove only unused symbols that *this* change created.

## Goal-Driven Execution

- Turn the task into a verifiable check, then loop until it passes.
- For multi-step work, state a short plan: step → verify.

## Build

```sh
make config [PRODUCT=<product>] [BOARD=<board>]
make -j
make qemu
```

- Default: `PRODUCT=core`, `BOARD=qemu-arm64`. ARM64 only (`qemu-arm64`, `arm64`, `vim3`, `as370`, `av400`, `rk3566`, `rk3588`).
- Output: `out/$(PRODUCT).$(BOARD)`. Do not commit `out/` or `prebuilt/`.
- After FIDL changes to partner SDK libraries, update matching goldens:
  - `sdk/fidl/<lib>/<lib>.api`
  - `sdk/fidl/<lib>/<lib>.api_summary.json`
  - `sdk/history/{7,8,9}/<lib>.api_summary.json`
- Copy the hash from the generated `*.api` under `out/` when `*_sdk_verify_api` fails; do not invent MD5s.

## Logging

Kernel debuglog serial lines use:

```text
[secs.ms] pid:tid> [cpu N] ...
```

`N` is `arch_curr_cpu_num` at write time (`dlog_header.cpu`, printed by `FormatHeader` in `zircon/kernel/lib/debuglog/debuglog_internal.h`). Userspace syslog (`console`, `console-launcher`) is unchanged.

## Git

- Do not commit `__pycache__/`, `out/`, or `prebuilt/`.
- Do not commit generated `.pyc` files.
- Keep diffs scoped to the request.
