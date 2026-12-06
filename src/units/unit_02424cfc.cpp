#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_023fe96c(void*);

extern "C" void fn_030ea2cc(void*);

extern "C" int fn_03794838(void*, void*, void*);

namespace {
typedef void (*Method)(void*);

struct VtableBlockOwner {
    char unknown_0[0x18];
    char block_18[8];
    Method* vtable;
};
} // namespace

extern "C" void fn_02424c38(void* object) {
    fn_023fe96c(object);
    static_cast<VtableBlockOwner*>(object)->vtable[19](
        static_cast<VtableBlockOwner*>(object)->block_18);
    if (fn_03794838(object, 0, 0) != 0) {
        fn_030ea2cc(object);
    }
}

extern "C" bool fn_02424d70(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02424d7c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02424d88(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02424d94(void* p) { return false; }

extern "C" bool fn_02424d9c(void* p) { return false; }

extern "C" bool fn_02424da4(void* p) { return true; }

extern "C" bool fn_02424dac(void* p) { return false; }

extern "C" bool fn_02424db4(void* p) { return false; }

extern "C" bool fn_02424dbc(void* p) { return true; }

extern "C" void* fn_02424dc8(void*, void*) { return 0; }

extern "C" int fn_02424dd0(const void*) { return 0; }

extern "C" bool fn_02424dd8(void* p) { return true; }

extern "C" void* fn_02424de0(const void*) { return 0; }

extern "C" bool fn_02424de8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02424dfc(void*) {}

extern "C" void* fn_02424e00(const void*, unsigned int) { return 0; }

extern "C" bool fn_02424e08(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ac44, data_1048ac48, data_100b1400, Pointer,
                            data_10487388, data_10487384, data_100b13f0, Pointer, data_10487130,
                            data_10487158, data_100b13e0, Token, data_10485ed4, data_10486d3c,
                            data_100b13d0, Token, data_10485ed0, data_10486d38, data_100b13c0);

extern "C" bool fn_02424e48(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
