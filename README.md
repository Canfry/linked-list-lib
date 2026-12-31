# llLibX

A linked-list library for C and C++, under active development.

llLibX aims to provide portable generic singly and doubly linked lists with explicit memory ownership, predictable error handling and a modern typed C++ interface.

## Project status

The repository is being refactored from an integer-only C++ linked-list implementation into a reusable C11/C++17 library. The original implementation is preserved under the annotated `legacy-cpp` tag.

The first planned release, v0.1.0, will focus on a generic C singly linked list. A production API and standalone distribution are not yet available.

## Planned features

- Generic element storage, including scalar values, strings, arrays and structures.
- Explicit copy and ownership-transfer operations.
- Configurable allocators and documented error handling.
- Standalone single-header and static library distributions.
- A typed C++17 RAII interface and iterators in a subsequent release.
- Doubly linked lists in a subsequent release.

## Development

The target language standards are ISO C11 and C++17. CMake and Ninja are the preferred development tools. GoogleTest, Google Benchmark and sanitizer builds are part of the planned quality workflow.

macOS, Linux and Windows on ARM64 and x86-64 are target platforms; the supported compiler/platform matrix will be published after verification. Installation and usage examples will be added when the production API is available.

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md) for development conventions and [CHANGELOG.md](CHANGELOG.md) for changes.

## License

MIT — see [LICENSE](LICENSE).
