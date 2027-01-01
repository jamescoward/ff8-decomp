# cc1, GCC 2.8.0 for the PlayStation

`cc1` is the C compiler proper of GCC, built to run on Linux. It calls itself `2.8.0 (mips-sony-psx)`, and stands for the
compiler of PsyQ 4.3.

- It is the same file, byte for byte, as `cc1` in `gcc-2.8.0-psx.tar.gz` of
  [decompals/old-gcc, release 0.12](https://github.com/decompals/old-gcc/releases/tag/0.12).
- Licence: GPL-2.0-or-later, as GCC of that time.
- Source: `gcc-2.8.0.tar.gz` from [ftp.gnu.org](https://ftp.gnu.org/gnu/gcc/), with the patches and the build steps in
  `gcc-2.8.0-psx.Dockerfile` of [old-gcc](https://github.com/decompals/old-gcc).

The source archive wasn't opened for this note, and `cc1` hasn't been built again from it to compare.
