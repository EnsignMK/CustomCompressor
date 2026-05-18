# Arithmetic Coding in C++

A rudimentary arithmetic coding implementation in C++.

I made this after watching this video:

https://www.youtube.com/watch?v=ouYV3rBtrTI

I thought the concept was cool, and it was also a good excuse to practice C++.

## Files

### `ari.cpp`

Version 1.

Takes in text, encodes it, and decodes it back.

```bash
g++ ari.cpp -o ari
./ari "hello world" "hello"
```

First argument: text used to build the frequency model.  
Second argument: text to encode and decode.

### `ariv2.cpp`

Version 2.

Takes in any file path and encodes the file contents.

```bash
g++ ariv2.cpp -o ariv2
./ariv2 charter.txt
```

You can pass other files too:

```bash
./ariv2 notes.txt
./ariv2 image.png
./ariv2 data.bin
```

## Notes


Current limitations:

- Uses `double`, so longer inputs may lose precision.
- `ariv2.cpp` currently encodes files but does not decode them yet.
- The encoded result is printed as a floating-point number.

## Author

MK
