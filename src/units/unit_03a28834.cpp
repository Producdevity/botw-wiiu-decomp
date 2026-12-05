#include "botw/teardown.h"

extern "C" bool fn_03a27bbc(void* p) { return true; }

extern "C" bool fn_03a27bc4(void* p) { return true; }

extern "C" bool fn_03a27bcc(void* p) { return true; }

extern "C" bool fn_03a27bd4(void* p) { return true; }

extern "C" void fn_03a27be8() {}

extern "C" void fn_03a28f80(void* object, unsigned flags);

extern "C" void fn_03a27bec(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03a28f80, 0, 0>(object, release_flags);
}

extern "C" bool fn_03a28868(const unsigned char* left, const unsigned char* right) {
    for (unsigned int index = 0; index < 64; ++index) {
        if (left[index] != right[index])
            return false;
        if (left[index] == 0)
            break;
    }
    return true;
}
