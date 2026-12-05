#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

typedef void (*Action)(void*);

extern "C" unsigned fn_023196c0(void* p) {
    char* object = (char*)p + 120;
    void* const* vtable = *(void* const* const*)((char*)p + 124);
    ((Action)vtable[7])(object);
    return *(unsigned*)object;
}

extern "C" unsigned char data_100843ac[];

extern "C" void fn_02e4ae28(void*);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023197c4(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        (*(const void**)((char*)object + 12)) = data_100843ac;
        fn_02e4ae28((char*)object + 16);
        fn_030eb73c((char*)object + 4, 2);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_02319cfc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02319d08(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02319d14(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02319d20(void* p) { return false; }

extern "C" bool fn_02319d28(void* p) { return false; }

extern "C" bool fn_02319d30(void* p) { return true; }

extern "C" bool fn_02319d38(void* p) { return false; }

extern "C" bool fn_02319d40(void* p) { return false; }

extern "C" bool fn_02319d48(void* p) { return true; }

extern "C" void* fn_02319d54(void*, void*) { return 0; }

extern "C" int fn_02319d5c(const void*) { return 0; }

extern "C" bool fn_02319d64(void* p) { return true; }

extern "C" void* fn_02319d6c(const void*) { return 0; }

extern "C" bool fn_02319d74(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02319d88(void*) {}

extern "C" void* fn_02319d8c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02319d94(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489d60, data_10489d64, data_10084380, Token,
                            data_10485ed4, data_10486d3c, data_10084360, Token, data_10485ed0,
                            data_10486d38, data_10084350);

extern "C" bool fn_02319d9c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
