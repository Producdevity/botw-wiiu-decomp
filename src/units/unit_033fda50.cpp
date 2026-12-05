extern "C" void fn_03a77f4c(int value, int result);

extern "C" void fn_033fc1c0(int value, int index) { fn_03a77f4c(value + 2812, index); }

extern "C" void fn_03a775ec(int value, int result);

extern "C" void fn_033fcf6c(int value, int index) { fn_03a775ec(value + 2468, index); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_033fda90(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}
