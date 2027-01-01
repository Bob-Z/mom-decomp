# mom-decomp

Master of Magic (DOS) decompilation project.

This repository contains:
- `decomp/` — decompilation toolchain, generated analysis artifacts, and reconstructed C source
- `original/` — place original Master of Magic game files here (not redistributed)

See [`decomp/README.md`](decomp/README.md) for decompilation details and project status.

## Prerequisites

- GCC / Make (`build-essential`)
- Python 3 + Capstone (for decomp tooling; see `decomp/requirements.txt`)
- SDL2 development libraries (for the SDL frontend)

On Debian/Ubuntu:

```sh
sudo apt-get update
sudo apt-get install -y build-essential pkg-config libsdl2-dev python3 python3-pip
pip install -r decomp/requirements.txt
```

## Original game files

Copy your original Master of Magic v1.31 files into `original/` (for example `MAGIC.EXE`, `WIZARDS.EXE`, and the `.LBX`/game data files).  
These files are ignored by git and are not included in this repository.

## Build / test (`test_runtime`)

`test_runtime` is built from the reconstructed C code. It compares/runtime-checks behavior against the original executables, so the original `MAGIC.EXE` and `WIZARDS.EXE` must be available.

```sh
cd decomp/src
make -j"$(nproc)" test_runtime
make check
```

`make check` runs `./test_runtime` from `decomp/src` and expects the original executables at `../../original/MAGIC.EXE` and `../../original/WIZARDS.EXE` (or `../../MAGIC.EXE` / `../../WIZARDS.EXE`).

## Build / run (`mom_sdl`)

Build the SDL2 frontend:

```sh
cd decomp/src
make -j"$(nproc)" sdl
```

Run it with a path to your original `MAGIC.EXE` (the game data files should be in the same directory as the EXE, typically `original/`):

```sh
cd decomp/src
./mom_sdl ../../original/MAGIC.EXE
```

Notes:
- If no argument is passed, `mom_sdl` defaults to `../../MAGIC.EXE`.
- The SDL window can be closed with the window close button.

## CI

GitHub Actions (`.github/workflows/ci.yml`) installs dependencies, builds `test_runtime`, and builds `mom_sdl`.  
It does not run `test_runtime` because original game executables are not available in CI.
