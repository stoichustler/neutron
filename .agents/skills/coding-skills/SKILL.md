---
name: coding-skills
description: Behavioral guidelines for writing, reviewing, or refactoring code. Use for any code change. Surgical edits, simplicity, stated assumptions, and compatibility of general-purpose code with existing callers and both QEMU and Rockchip.
license: MIT
when-to-use: writing code, reviewing code, refactoring, implementing a feature, fixing a bug
---

# Karpathy Guidelines

Behavioral guidelines to reduce common LLM coding mistakes, derived from [Andrej Karpathy's observations](https://x.com/karpathy/status/2015883857489522876) on LLM coding pitfalls.

**Tradeoff:** These guidelines bias toward caution over speed. For trivial tasks, use judgment.

## 1. Think Before Coding

**Don't assume. Don't hide confusion. Surface tradeoffs.**

Before implementing:
- State your assumptions explicitly. If uncertain, ask.
- If multiple interpretations exist, present them - don't pick silently.
- If a simpler approach exists, say so. Push back when warranted.
- If something is unclear, stop. Name what's confusing. Ask.

## 2. Simplicity First

**Minimum code that solves the problem. Nothing speculative.**

- No features beyond what was asked.
- No abstractions for single-use code.
- No "flexibility" or "configurability" that wasn't requested.
- No error handling for impossible scenarios.
- If you write 200 lines and it could be 50, rewrite it.

Ask yourself: "Would a senior engineer say this is overcomplicated?" If yes, simplify.

## 3. Surgical Changes

**Touch only what you must. Clean up only your own mess.**

When editing existing code:
- Don't "improve" adjacent code, comments, or formatting.
- Don't refactor things that aren't broken.
- Match existing style, even if you'd do it differently.
- If you notice unrelated dead code, mention it - don't delete it.

When your changes create orphans:
- Remove imports/variables/functions that YOUR changes made unused.
- Don't remove pre-existing dead code unless asked.

The test: Every changed line should trace directly to the user's request.

## 4. Goal-Driven Execution

**Define success criteria. Loop until verified.**

Transform tasks into verifiable goals:
- "Add validation" → "Write tests for invalid inputs, then make them pass"
- "Fix the bug" → "Write a test that reproduces it, then make it pass"
- "Refactor X" → "Ensure tests pass before and after"

For multi-step tasks, state a brief plan:
```
1. [Step] → verify: [check]
2. [Step] → verify: [check]
3. [Step] → verify: [check]
```

Strong success criteria let you loop independently. Weak criteria ("make it work") require constant clarification.

Name the check. Do not compile, flash, or run it — the user verifies. Offer a brief hint only.

## 5. Compatibility (general-purpose)

**A general-purpose change must keep existing callers and both platforms working.**

General-purpose means shared code: not QEMU-only, not Rockchip-only.

- Do not specialize a shared path for one board unless the caller already branches.
- New shared API: keep the old contract, or add a parallel path. Do not break QEMU to land RK, or the reverse.
- Match types, endianness, error returns, and `#ifdef` / GN flags already used at the call sites.
- If compatibility needs a wider common-code edit, stop and ask (project rule 1).

Ask yourself: "Would this still work on the other platform and with current callers?" If no, do not land it as a silent break.
