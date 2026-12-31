# Contributing to llLibX

The project is in its initial development stage. Suggestions, bug reports and focused changes are welcome.

## Development workflow

Discuss substantial API or ownership changes before implementing them. Use a focused branch, small descriptive commits and a pull request. Include the motivation, tests and any compatibility or performance impact. Keep unrelated formatting changes out of a functional patch.

## Standards and formatting

Use C11 and C++17 without mandatory compiler extensions, four spaces, attached braces and a 100-column target. C pointers use `int *pointer`; C++ pointers and references use `int* pointer` and `const T& value`. Use the repository formatting configurations:

```sh
python3 tools/format.py --check
```

Legacy formatting differences may remain during refactoring. Do not edit generated distribution files directly.

## Tests and verification

Use CMake and the documented project targets once available. Add tests for normal operations, edge cases, ownership and allocation failures. Run applicable sanitizer checks and benchmark performance-sensitive changes in an optimized build separate from sanitizers. Report the compiler, platform and relevant commands for reproducible results.

## API changes

Document ownership, lifetime/invalidation, errors and complexity. Keep the C interface compatible with C consumers, never let exceptions cross its boundary, and avoid imposing developer dependencies on consumers.

## Licensing

The project is MIT-licensed. Submit only material you have the right to contribute under that license; preserve applicable third-party notices.
