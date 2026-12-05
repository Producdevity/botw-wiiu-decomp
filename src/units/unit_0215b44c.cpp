#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_03117f30(void*, unsigned);

extern "C" void fn_0378da14(void* handle);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0378da14((char*)object + 0x44);
        fn_03117f30(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_0215aac0(void* object, unsigned flags) { destroy(object, flags); }

extern "C" unsigned data_104a2fa8;

extern "C" float data_104a2fac;

extern "C" float data_104a2fb0;

extern "C" unsigned data_104a2fb4;

extern "C" const float data_10030ce8;

extern "C" const float data_10030cec;

extern "C" void fn_0215b44c() {
    data_104a2fa8 = 0;
    data_104a2fac = data_10030ce8;
    data_104a2fb0 = data_10030cec;
    data_104a2fb4 = 0x8004efu;
}

extern "C" bool fn_0215b4e0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0215b4ec(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0215b4f8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0215b504(void* p) { return false; }

extern "C" bool fn_0215b50c(void* p) { return false; }

extern "C" bool fn_0215b514(void* p) { return true; }

extern "C" bool fn_0215b51c(void* p) { return false; }

extern "C" bool fn_0215b524(void* p) { return false; }

extern "C" bool fn_0215b52c(void* p) { return true; }

extern "C" void* fn_0215b538(void*, void*) { return 0; }

extern "C" int fn_0215b540(const void*) { return 0; }

extern "C" bool fn_0215b548(void* p) { return true; }

extern "C" void* fn_0215b550(const void*) { return 0; }

extern "C" bool fn_0215b558(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0215b56c(void*) {}

extern "C" void* fn_0215b570(const void*, unsigned int) { return 0; }

extern "C" bool fn_0215b728(void*, const void*) { return true; }

extern "C" unsigned fn_0215b730(void* p) { return *(unsigned*)(*(char**)((char*)p + 20) + 0); }

extern "C" unsigned fn_0215b73c(void* p) { return *(unsigned*)(*(char**)((char*)p + 24) + 0); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10487e88, data_10487e84, data_10030c9c, Pointer,
                            data_10487e80, data_10487e7c, data_10030c7c, Pointer, data_10487e78,
                            data_10487e74, data_10030c6c, Token, data_10485ed4, data_10486d3c,
                            data_10030c5c, Token, data_10485ed0, data_10486d38, data_10030c4c);

extern "C" bool fn_0215b748(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
