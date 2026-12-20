# Build

You need [devkitPro](https://devkitpro.org/wiki/Getting_Started) with the `3ds-dev` packages, and Python 3.11 or newer. No files from a console are needed.

```
make
python -I tools/make_release.py --version 1.0
```

The result is `dist/sd` (copy its content to the root of the SD Card) and a zip with the same content.

## How it works

See [how-it-works/en.md](how-it-works/en.md). For building, two things matter:

- `data/kit.bin` holds the rules for every file the app makes. Its format is explained at the top of `tools/make_kit.py`. Making a new kit needs the files of your own console, so the plan for it is not included.
- `gm9/kor-feature-unlock.gm9` is made from the kit by `tools/make_gm9.py`. `make -C tests` checks that it is up to date.

## Tests on a PC

You need GCC, make and Python. The tests use made-up files only.

```
make -C tests
```
