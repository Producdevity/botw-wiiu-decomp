#include "botw/teardown.h"
#include "botw/zeroed_pair.h"

extern "C" void fn_02f2ab30(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_02f2ae78(void* p) { return (char*)p + 76; }

extern "C" void* fn_02f2ae80(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* fn_02f2aec0(void* storage) { return zeroed_pair::construct(storage); }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_02f2b520(const unsigned* value) { return *value; }

// Observed behavior: write a 32-bit word. Original type and symbol names are unknown.
extern "C" void fn_02f2b528(unsigned* destination, unsigned value) { *destination = value; }
