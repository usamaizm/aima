# AIMA

[![AIMA CI](https://github.com/usamaizm/aima/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/usamaizm/aima/actions/workflows/ci.yml)

AIMA is an experimental project for exploring modular AI architecture and the coordination of learning, reasoning, vision, and language components.

## Current status

The default executable is a small, deterministic C11 integration prototype. It demonstrates module boundaries, explicit data flow, and a bounded self-improvement loop only; it does not train a model, perform real image recognition, provide natural-language understanding, or demonstrate artificial general intelligence.

The repository also contains earlier experiments and module sketches. Treat them as research material unless they are included in the supported build and covered by tests.

## Build and run

A C11 compiler and Make are required.

```sh
make
./aima
make test
make clean
```

## What the prototype does

Each iteration runs the same deterministic pipeline:

```
environment -> vision -> reasoning -> language
                   learning <- observes every stage
```

- **Environment:** generates a reproducible sample observation. No clock, seed, or external input is involved.
- **Vision:** turns the observation into image dimensions and a detected-object count.
- **Reasoning:** accumulates detected objects into an inspectable knowledge base and counts inferences.
- **Language:** generates a report from the observation text and reasoning state, tracking vocabulary and token counts.
- **Learning:** scores the knowledge gained in the cycle and updates its learning rate. The loop stops when the retry budget is exhausted or progress stalls, so a run always terminates and always produces identical output.

This is architecture demonstration code, not a model. Every value is computed so that integration behavior is reproducible and testable.

## Architecture direction

- **Learning:** maintain explicit learning-state metadata and a bounded improvement loop.
- **Reasoning:** transform observations into inspectable knowledge updates.
- **Vision:** define an interface for image and visual-feature inputs.
- **Language:** generate output from the reasoning state through a small, testable interface.
- **Coordination:** keep module contracts explicit so implementations can be replaced independently.
- **Determinism:** keep sample data and feedback computed rather than random.

Real model, sensor, and dataset integrations are future work.

## Development principles

1. Distinguish architecture demonstrations from implemented AI capabilities.
2. Keep module interfaces small and testable.
3. Prefer deterministic tests over random success scores.
4. Make resource ownership and concurrency explicit before adding parallel execution.
5. Do not claim autonomy, safety, or general intelligence without reproducible evidence.

## Ecosystem

AIMA is one component in the broader [open technology ecosystem](https://github.com/usamaizm/AIDB/blob/main/docs/ECOSYSTEM_INTEGRATION.md). It should integrate through documented interfaces rather than duplicate the responsibilities of AIID, AIDB, or the operating-system projects.

## Contributor attribution

Follow the [shared contributor attribution protocol](https://github.com/usamaizm/AIDB/blob/main/docs/CONTRIBUTOR_ATTRIBUTION.md). Keep the authenticated GitHub actor separate from a contributor's self-declared identity; never infer authorship from account metadata or commit style.
