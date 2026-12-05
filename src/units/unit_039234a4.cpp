extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0392382c(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

// Observed behavior: write three float components in observed order. Original type and symbol names
// are unknown.
extern "C" void fn_03923858(float* values, float x, float y, float z) {
    values[1] = y;
    values[2] = z;
    values[0] = x;
}

extern "C" bool fn_0392386c(void* object, int value) {
    unsigned char* field = (unsigned char*)((char*)object + 0);
    int bits = *field & value;
    return bits != 0;
}

extern "C" bool fn_03923880(unsigned char* flags, unsigned mask) { return (*flags & mask) == mask; }

extern "C" const float data_105952c8;

extern "C" float fn_03924ed8(void* p) { return data_105952c8; }

extern "C" {
extern float data_10339458;
}

extern "C" float fn_03924ee4(void) { return data_10339458; }
