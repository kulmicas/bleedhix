[![BloodPkg](https://bloodpkg.org/badge/kulmicas/bleedhix.svg)](https://bloodpkg.org/pkg/kulmicas/bleedhix/)

<p align="center"><img src="art/wordmark-shadow.png" alt="Bleedhix" width="480"></p>

A modal terminal editor written in Blood, with Helix-style keys. macOS and Linux.

## Install on Mac

```sh
brew install kulmicas/tap/bleedhix
bx file.rs
```

Needs Apple Silicon and macOS 15 or newer.

## Build from source

```sh
blood pkg fetch
blood build -o build/bx
build/bx file.rs
```

Needs Blood 0.0.19 and Clang 16 or newer. Config goes in `~/.config/bleedhix`.
