minor

simavr runs a timer in CTC with ICR as its top, so that a sketch on such a timer sees its
interrupts in `make self-check`: AtmegaTimer's Timer1 to Timer5 count so. Ubuntu's simavr 1.6 and
simavr's own branch took OCRnA as the top there and never raised the interrupt at it.

- **simavr from its sources:** the dev container builds it by `.devcontainer/simavr.sh` at
  `ARG SIMAVR_COMMIT` of the `Dockerfile`, on a fork that carries the fix until simavr takes its
  pull request 620; CI builds the same through the action `simavr`, kept between runs.
- **`tools/self_check.sh`** reads the UART where this simavr writes it, on stdout.

On the update: rebuild the dev container (**Dev Containers: Rebuild Container**), as
`make self-check` reads the UART of the new simavr only. A project whose `ci.yml` the update merges
without a conflict needs nothing more; one that added packages to the step of the examples job
that installed `simavr` keeps them there and drops `simavr`.
