# Token spend

Cheap Grok use in this tree. Project rules stay in `AGENTS.md`. Skill: `.agents/skills/coding-skills/`.

Each turn resends system + skills + MCP + the whole thread. Input replay dominates. Output and reasoning add more.

```text
  ┌─────────────────────────────────────────────────────────┐
  │  one turn                                               │
  │  ┌──────────┐ ┌────────┐ ┌─────┐ ┌────────────────────┐ │
  │  │ system   │ │ skills │ │ MCP │ │ conversation so far│ │
  │  │ AGENTS.md│ │ listing│ │even │ │ prompts + tools    │ │
  │  └──────────┘ └────────┘ │dead │ └────────────────────┘ │
  │                          └─────┘                        │
  │                     ▼                                   │
  │              + this reply  (+ reasoning if effort high) │
  └─────────────────────────────────────────────────────────┘
```

## Cheap vs expensive

```text
cheap                              expensive
─────────────────────────────      ─────────────────────────────
one job / session                  mixed long thread
named path + symbol                "look around" the tree
one ask per turn                   bring-up + docs + refactor
/effort low|medium                 /effort high|xhigh for lookup
no subagent for one file           spawn children by default
no web/MCP unless needed           unused MCP still announced
/new when topic changes            /resume a fat session
/compact keep <what matters>       wait for auto-compact (~85%)
short AGENTS.md + one skill        fat rules / extra skills
point at 20 lines                  paste make -j logs
plan first, then edit              wide rewrite unasked
```

## Session

```text
new topic ──► /new
dead dumps ─► /compact keep the UART map
window full ► auto-compact ~85%   (too late; compact earlier)
fat resume ─► don't; start /new
watch ──────► /context   /session-info   status-line `context`
spend ──────► /usage     grok usage <session-id>
```

`/compact-mode` is UI padding. It does not save tokens.

## Prompt (this tree)

Neutron is huge. Wide walks burn tokens with no extra insight.

```text
you
 │  "proton/lk/platform/rockchip/…  change X"
 │  one concrete ask
 ▼
agent
 ├─ grep / read named path
 ├─ edit platform code
 ├─ common code? ask, wait
 └─ hint make … ; stop   (you compile)
```

Do not: list the repo root, grep with no path, paste a whole tree, mix unrelated jobs.

If the task looks like a wide walk / many files / long rewrite: agent asks first (`AGENTS.md` rule 6).

## Knobs

| | |
|--|--|
| `/effort low` | lookup, comments, small edits |
| `/effort high` | real design only |
| subagents | not for one file; each child has its own window |
| web / browse / image | off unless needed |
| MCP (`ones`) | announced every turn even if auth failed; disable if unused |
| skills / `AGENTS.md` | paid every turn; keep both short |

## Already cheap here

```text
AGENTS.md          short, six rules
coding-skills      one skill
compile / flash    user, not the agent
proton/reference   diagram + brief text
```

Do not grow those without a reason.

---

EVERYDAY'S A HUSTLE
