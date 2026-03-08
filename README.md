# Oobber

Utility for unpacking Criterion Games PackedOobbs.

For more information, see [Packed OOBB on the Burnout Wiki](https://burnout.wiki/wiki/Renderable/Packed_OOBB).

### Usage

```
Usage: Oobber mode [data]

Modes:
  h     Help - Print help.
  u     Unpack - Convert a PackedOobb to a matrix.
        Required argument: the PackedOobb data as hexadecimal.
  p     Pack - Convert a matrix to a PackedOobb. (unimplemented)
        Required argument: the matrix data as hexadecimal.

Examples:
  Oobber u 4100F0BDCF52973287AD0B6FFF00007E
```

### Important notes

* Oobber's output is marginally different to the output on PS3/X360. This is due to architectural differences and is expected behavior.
* Packing is currently unimplemented.
