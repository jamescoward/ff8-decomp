# cc1, GCC 2.7.2 for the PlayStation

`cc1` is the C compiler proper of GCC, built to run on Linux. It calls itself
`cygnus-2.7.2-970404 SN32.3.7.0004 (SonyPSX)`, and stands for the compiler of PsyQ 4.1.

- It is the same file, byte for byte, as `cc1` in `gcc-2.7.2-cdk.tar.gz` of
  [decompals/old-gcc, release 0.15](https://github.com/decompals/old-gcc/releases/tag/0.15).
- Licence: GPL-2.0-or-later. The text is `COPYING` in the source.
- Source: [b18.tar.gz](https://github.com/decompals/old-gcc/releases/download/0.14/b18.tar.gz), with the patches and the
  build steps in `gcc-2.7.2-cdk.Dockerfile` of [old-gcc](https://github.com/decompals/old-gcc).

It hasn't been built again from that source to compare.
