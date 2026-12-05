typedef int s32;

extern "C" void* fn_0308e578(unsigned);

extern "C" int fn_030cb1b4(void*, void*, void*);

namespace {
struct Triple {
    s32 first;
    s32 second;
    s32 third;
    s32 combined;
};
} // namespace

extern "C" void* fn_030ca808(void* object, s32* first, s32* second, s32* third) {
    void* result;

    result = object;
    if ((result != 0) || (result = fn_0308e578(0x10U), ((result == 0) == 0))) {
        ((Triple*)result)->first = *first;
        ((Triple*)result)->second = *second;
        ((Triple*)result)->third = *third;
        ((Triple*)result)->combined = fn_030cb1b4(first, second, third);
    }
    return result;
}

// Observed behavior: write a 32-bit word. Original type and symbol names are unknown.
extern "C" void fn_030ca988(unsigned* destination, unsigned value) { *destination = value; }

// Observed behavior: write a 32-bit word. Original type and symbol names are unknown.
extern "C" void fn_030ca990(unsigned* destination, unsigned value) { *destination = value; }

typedef unsigned int u32;

extern "C" void fn_030ca990(unsigned*, unsigned);

extern "C" void fn_030ca998(u32* storage, u32 value) {
    u32* target;

    target = storage;
    if ((target != 0) || (target = (u32*)(fn_0308e578(4U)), ((target == 0) == 0))) {
        fn_030ca990(target, value);
    }
}

// Observed behavior: write a 32-bit word. Original type and symbol names are unknown.
extern "C" void fn_030caa0c(unsigned* destination, unsigned value) { *destination = value; }

// Observed behavior: write a 32-bit word. Original type and symbol names are unknown.
extern "C" void fn_030caa14(unsigned* destination, unsigned value) { *destination = value; }

// Observed behavior: write a 32-bit word. Original type and symbol names are unknown.
extern "C" void fn_030caa1c(unsigned* destination, unsigned value) { *destination = value; }

// Observed behavior: write a 32-bit word. Original type and symbol names are unknown.
extern "C" void fn_030caa24(unsigned* destination, unsigned value) { *destination = value; }
