#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

typedef int s32;

extern "C" void fn_02b27110(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

extern "C" void fn_02375990(void* object, s32 flags) {
    if (object != 0) {
        fn_02b27110((char*)object + 0x24, 2U);
        fn_030eb73c((char*)object + 4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_023759f0(void* p) { return true; }

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" unsigned char data_10092a4c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02375d64(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10092a4c;
    }
    fn_030e9be0(self, (char*)self + 16, &key);
}

extern "C" bool fn_02375de4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02375df0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02375dfc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02375e08(void* p) { return false; }

extern "C" bool fn_02375e10(void* p) { return false; }

extern "C" bool fn_02375e18(void* p) { return true; }

extern "C" bool fn_02375e20(void* p) { return false; }

extern "C" bool fn_02375e28(void* p) { return false; }

extern "C" bool fn_02375e30(void* p) { return true; }

extern "C" void* fn_02375e3c(void*, void*) { return 0; }

extern "C" int fn_02375e44(const void*) { return 0; }

extern "C" bool fn_02375e4c(void* p) { return true; }

extern "C" void* fn_02375e54(const void*) { return 0; }

extern "C" bool fn_02375e5c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02375e70(void*) {}

extern "C" void* fn_02375e74(const void*, unsigned int) { return 0; }

extern "C" bool fn_02375e7c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a228, data_1048a22c, data_100929f0, Token,
                            data_10485ed4, data_10486d3c, data_100929e0, Token, data_10485ed0,
                            data_10486d38, data_100929d0);

extern "C" bool fn_02375e84(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
