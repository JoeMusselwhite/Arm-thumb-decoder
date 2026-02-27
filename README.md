# ARM Thumb Instruction Decoder

A simple C++ tool that decodes common 16-bit Thumb instructions from hex input.

## Why Arm-relevant?
Thumb is the compressed instruction set used in most Arm Cortex processors for code density in embedded/mobile systems — understanding decoding helps with low-level debugging, optimization, and simulation at Arm.

## Build & Run
```bash
mkdir build && cd build
cmake ..
make
./thumb_decoder