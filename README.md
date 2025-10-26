# fxchg: Atomic File Exchange Utility

## Project Overview

`fxchg` is a minimalist command-line utility for Linux designed to perform an atomic exchange of two files.

Unlike manual exchange operations (which involve multiple mv commands and are vulnerable to race conditions),
this utility leverages the Linux-specific `renameat2` system call with the `RENAME_EXCHANGE` flag.

This guarantees that the exchange operation either completes fully or fails entirely, ensuring data integrity
in concurrent environments.

The program uses the standard glibc wrapper for `renameat2` and requires two file paths as arguments.

## Prerequisites

To build and run `fxchg`, you need:

* Linux Kernel 3.15+: The `RENAME_EXCHANGE` functionality was introduced in this kernel version.
* A C Compiler: (e.g., GCC or Clang).
* CMake 3.10+: Used for project configuration and building.

## Building the Utility

Follow these standard steps to build the executable using CMake:

Create and enter the build directory:

```sh
mkdir build
cd build
```

Configure the project using CMake:

```sh
cmake ..
```

Compile the executable:

```sh
make
```

The final executable, named `fxchg`, will be located in the `build/` directory.

## Usage

The utility requires two file paths as input.

## Syntax

```sh
./fxchg <file1_path> <file2_path>
```

## Execution Example

Imagine you have two files:

* `data/draft.txt` contains: "This is the draft version."
* `data/final.txt` contains: "FINAL Approved Content."

After running the exchange:

```sh
./fxchg data/draft.txt data/final.txt
```

The files are atomically exchanged:

* `data/draft.txt` now contains: "FINAL Approved Content."
* `data/final.txt` now contains: "This is the draft version."

## Important Constraint

* Same Filesystem: This operation can only be performed if both files reside on the same mounted filesystem. If they are on different filesystems, the operation will fail with an `EXDEV` error.

