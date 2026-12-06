#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02092ee4(void*, int);

extern "C" void fn_020eba44(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_02092ee4((char*)object + 0x70, 2);
        fn_020eba44(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_0207b0a8(void* object, unsigned flags) { destroy(object, flags); }

extern "C" void fn_020ebafc(void*, void*);

namespace {
struct FlagVtableHolder {
    char unknown_0[0x74];
    signed char flag_74;
    char unknown_75[3];
    void* const* vtable_78;
};
} // namespace

extern "C" void fn_0207b204(void* object, void* argument) {
    void* const* vtable;
    fn_020ebafc(object, argument);
    static_cast<FlagVtableHolder*>(object)->flag_74 = 0;
    (reinterpret_cast<int (*)(void*, void*)>(
        (vtable = static_cast<FlagVtableHolder*>(object)->vtable_78)[17]))(
        static_cast<char*>(object) + 0x70, argument);
}

extern "C" unsigned data_1049b938;

extern "C" float data_1049b93c;

extern "C" float data_1049b940;

extern "C" unsigned data_1049b944;

extern "C" const float data_1000dd90;

extern "C" const float data_1000dd94;

extern "C" void fn_0207b5f0() {
    data_1049b938 = 0;
    data_1049b93c = data_1000dd90;
    data_1049b940 = data_1000dd94;
    data_1049b944 = 0x8004efu;
}

extern "C" bool fn_0207b730(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0207b73c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0207b748(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0207b754(void*) { return false; }

extern "C" bool fn_0207b75c(void*) { return false; }

extern "C" bool fn_0207b764(void*) { return true; }

extern "C" bool fn_0207b76c(void*) { return false; }

extern "C" bool fn_0207b774(void*) { return true; }

extern "C" void* fn_0207b780(void*, void*) { return 0; }

extern "C" int fn_0207b788(const void*) { return 0; }

extern "C" bool fn_0207b790(void*) { return true; }

extern "C" void* fn_0207b798(const void*) { return 0; }

extern "C" bool fn_0207b7a0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0207b7b4(void*) {}

extern "C" void* fn_0207b7b8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0207b7c0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10486f54, data_10486f58, data_1000dcfc, Pointer,
                            data_10486f4c, data_10486f50, data_1000dcec, Pointer, data_10485ed4,
                            data_10486d3c, data_1000dcdc, Pointer, data_10485ed0, data_10486d38,
                            data_1000dccc);

extern "C" bool fn_0207b7c8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
