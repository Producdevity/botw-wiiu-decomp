#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_020f4078(void*, unsigned);

extern "C" void fn_02b44da0(void*, int);

extern "C" void fn_0308e6d0(void*);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_02b44da0((char*)object + 0xF8, 2);
        fn_020f4078(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_02341de0(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_02342234(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02342240(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0234224c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02342258(void* p) { return false; }

extern "C" bool fn_02342260(void* p) { return false; }

extern "C" bool fn_02342268(void* p) { return true; }

extern "C" bool fn_02342270(void* p) { return false; }

extern "C" bool fn_02342278(void* p) { return false; }

extern "C" bool fn_02342280(void* p) { return true; }

extern "C" void* fn_0234228c(void*, void*) { return 0; }

extern "C" int fn_02342294(const void*) { return 0; }

extern "C" bool fn_0234229c(void* p) { return true; }

extern "C" void* fn_023422a4(const void*) { return 0; }

extern "C" bool fn_023422ac(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023422c0(void*) {}

extern "C" void* fn_023422c4(const void*, unsigned int) { return 0; }

extern "C" bool fn_023422cc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10489140, data_10489144, data_10089dd0, Pointer,
                            data_1048778c, data_10487790, data_10089dc0, Pointer, data_10487784,
                            data_10487788, data_10089db0, Token, data_10485ed4, data_10486d3c,
                            data_10089da0, Token, data_10485ed0, data_10486d38, data_10089d90);

extern "C" bool fn_023422dc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
