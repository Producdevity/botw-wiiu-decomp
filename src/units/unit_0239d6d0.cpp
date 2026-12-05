#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void* fn_0239d378(void* p) { return (char*)p + 24; }

extern "C" void* fn_0239d380(void* p) { return (char*)p + 16; }

extern "C" void fn_02b551d8(void*, int);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_02b551d8((char*)object + 0x28, 2);
        fn_030eb73c((char*)object + 4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_0239d44c(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_0239d4ac(void* p) { return true; }

extern "C" bool fn_0239d724(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0239d730(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0239d73c(void* p) { return false; }

extern "C" bool fn_0239d744(void* p) { return false; }

extern "C" bool fn_0239d74c(void* p) { return true; }

extern "C" bool fn_0239d754(void* p) { return false; }

extern "C" bool fn_0239d75c(void* p) { return false; }

extern "C" bool fn_0239d764(void* p) { return true; }

extern "C" void* fn_0239d770(void*, void*) { return 0; }

extern "C" int fn_0239d778(const void*) { return 0; }

extern "C" bool fn_0239d780(void* p) { return true; }

extern "C" void* fn_0239d788(const void*) { return 0; }

extern "C" bool fn_0239d790(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0239d7a4(void*) {}

extern "C" void* fn_0239d7a8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0239d7b0(void*, const void*) { return true; }
