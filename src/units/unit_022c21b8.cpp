#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_022c19dc(void* p) { return true; }

extern "C" bool fn_022c19e4(void* p) { return true; }

extern "C" bool fn_022c19ec(void* p) { return true; }

extern "C" const unsigned char data_10549dd0[];

extern "C" const void* fn_022c19f8() { return data_10549dd0; }

extern "C" void fn_022c059c(void*, unsigned);

extern "C" void fn_02b61568(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_02b61568((char*)object + 0x94, 2U);
        fn_022c059c(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_022c1b18(void* object, unsigned flags) { destroy(object, flags); }

extern "C" int fn_022c0a18(void*);

extern "C" void* fn_02b16ef0(void*);

extern "C" void* fn_037966a8(void*);

extern "C" void fn_022c2170(void** holder) {
    if (fn_022c0a18(holder) != 0) {
        void* target = fn_037966a8(*holder);
        if (target != 0) {
            fn_02b16ef0(target);
        }
    }
}

extern "C" bool fn_022c220c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022c2218(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022c2224(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022c2230(void* p) { return false; }

extern "C" bool fn_022c2238(void* p) { return false; }

extern "C" bool fn_022c2240(void* p) { return true; }

extern "C" bool fn_022c2248(void* p) { return false; }

extern "C" bool fn_022c2250(void* p) { return false; }

extern "C" bool fn_022c2258(void* p) { return true; }

extern "C" void* fn_022c2264(void*, void*) { return 0; }

extern "C" int fn_022c226c(const void*) { return 0; }

extern "C" bool fn_022c2274(void* p) { return true; }

extern "C" void* fn_022c227c(const void*) { return 0; }

extern "C" bool fn_022c2284(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022c2298(void*) {}

extern "C" void* fn_022c229c(const void*, unsigned int) { return 0; }

extern "C" bool fn_022c22a4(void*, const void*) { return true; }

extern "C" bool fn_022c22ac(void* p) { return true; }

extern "C" bool fn_022c22b4(void* p) { return true; }

extern "C" bool fn_022c22bc(void* p) { return true; }

extern "C" const void* fn_022c22c4() { return data_10549dd0; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104897f4, data_104897f8, data_10074984, Pointer,
                            data_1048775c, data_10487758, data_10074974, Pointer, data_10485ed4,
                            data_10486d3c, data_10074964, Pointer, data_10485ed0, data_10486d38,
                            data_10074954);

extern "C" bool fn_022c22d0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
