#include "botw/ghs_intrinsics.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_02324fcc(void* p) { return (char*)p + 60; }

extern "C" void fn_02b61568(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_02b61568((char*)object + 0xB8, 2U);
        fn_030eb73c((char*)object + 4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_023251c0(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_02325220(void* p) { return true; }

extern "C" bool fn_02327b9c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02327be0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02327bec(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02327bf8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02327c04(void* p) { return false; }

extern "C" bool fn_02327c0c(void* p) { return false; }

extern "C" bool fn_02327c14(void* p) { return true; }

extern "C" bool fn_02327c1c(void* p) { return false; }

extern "C" bool fn_02327c24(void* p) { return false; }

extern "C" bool fn_02327c2c(void* p) { return true; }

extern "C" void* fn_02327c38(void*, void*) { return 0; }

extern "C" int fn_02327c40(const void*) { return 0; }

extern "C" bool fn_02327c48(void* p) { return true; }

extern "C" void* fn_02327c50(const void*) { return 0; }

extern "C" bool fn_02327c58(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02327c6c(void*) {}

extern "C" void* fn_02327c70(const void*, unsigned int) { return 0; }

extern "C" bool fn_02327e08(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489e24, data_10489e20, data_100863b8, Pointer,
                            data_104881d4, data_104881d0, data_100863a8, Pointer, data_10485ed4,
                            data_10486d3c, data_10086388, Pointer, data_10485ed0, data_10486d38,
                            data_10086378);

extern "C" bool fn_02327e10(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
