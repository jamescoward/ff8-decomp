# pycgfx

A writer of the 3DS's CGFX model format (the HOME Menu banner's), by Floogle: https://github.com/skyfloogle/pycgfx
(MIT, `LICENSE`), at commit 6c2e0cd53a5f4c3265b9aa9a1f30806f8291116e.

- `cgfx/`: the library, unchanged (without its `swizzler.py`, which needs Pillow and isn't used).
- `convert.py`: its `main.py` (glTF to CGFX) without the command line and the file loading: the `gltflib` and Pillow
  imports are removed, the three accessor/texture readers take plain objects that carry their bytes, and the default
  sampler and material come from the caller. Nothing else is changed.

Copied from ff9-3ds `third_party/pycgfx` (https://github.com/maurizi/ff9-3ds, commit c7566b9). `port/tools/banner_model.py` drives it.
