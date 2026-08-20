# Small C vector subject

This subject is the C analogue of the proposed `std::vector` experiment. It uses a
plain struct plus a `cvector_at` accessor without a hand-written oracle contract.
Frama-C/WP-RTE discovers the memory-access obligation, while the dynamic trace and
benign corpus define the workflow scope.

Generate obligations from this directory with:

```sh
frama-c -wp -wp-rte -wp-prover Coq -wp-interactive=update \
  -wp-fct cvector_at cvector.c \
  -wp-session ./wp-session
```

Then run subject mode from `proof-search` using a configuration with
`repair.validation_first_mode` disabled. Validation-first mode is intended for a
replayable input population and is not needed for this static local example.
