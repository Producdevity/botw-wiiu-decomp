#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void fn_02b61568(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_02b61568((char*)object + 0x2C, 2U);
        fn_030eb73c((char*)object + 4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_0245d030(void* object, unsigned flags) { destroy(object, flags); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02345928(void*, const void*);

extern "C" unsigned char data_100bb0e4[];

extern "C" void* fn_0245d090(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(72);
        if (!storage)
            return storage;
    }
    fn_02345928(storage, arg);
    *(const void**)((char*)storage + 12) = data_100bb0e4;
    return storage;
}

extern "C" bool fn_0245d444(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0245d450(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0245d45c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0245d468(void*) { return false; }

extern "C" bool fn_0245d470(void*) { return false; }

extern "C" bool fn_0245d478(void* p) { return true; }

extern "C" bool fn_0245d480(void* p) { return false; }

extern "C" bool fn_0245d488(void* p) { return false; }

extern "C" bool fn_0245d490(void*) { return true; }

extern "C" void fn_0245d498(void*) {}

extern "C" void* fn_0245d49c(void*, void*) { return 0; }

extern "C" int fn_0245d4a4(const void*) { return 0; }

extern "C" bool fn_0245d4ac(void*, void*, void*) { return true; }

extern "C" void* fn_0245d4b4(const void*) { return 0; }

extern "C" bool fn_0245d4bc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0245d4d0(void*) {}

extern "C" void* fn_0245d4d4(const void*, unsigned int) { return 0; }

extern "C" bool fn_0245d4dc(void*, const void*) { return true; }
