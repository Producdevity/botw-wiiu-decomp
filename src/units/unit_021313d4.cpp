#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02130710(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02130848(void* p) { return true; }

extern "C" bool fn_02130c14(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02130c58(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02130c64(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02130c70(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02130c7c(void* p) { return false; }

extern "C" bool fn_02130c84(void* p) { return false; }

extern "C" bool fn_02130c94(void* p) { return false; }

extern "C" bool fn_02130c9c(void* p) { return false; }

extern "C" bool fn_02130ca4(void* p) { return true; }

extern "C" void* fn_02130cb0(void*, void*) { return 0; }

extern "C" int fn_02130cb8(const void*) { return 0; }

extern "C" bool fn_02130cc0(void* p) { return true; }

extern "C" void* fn_02130cc8(const void*) { return 0; }

extern "C" bool fn_02130cd0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02130ce4(void*) {}

extern "C" void* fn_02130ce8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02131034(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487b10, data_10487b14, data_10028b08, Token,
                            data_10485ed4, data_10486d3c, data_10028af8, Token, data_10485ed0,
                            data_10486d38, data_10028ae8);

extern "C" bool fn_0213103c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

struct Opaque_021310f8 {
    unsigned char unknown_00[24];
    const void* vtable;
    unsigned char unknown_1c[68];
    unsigned char handle[12];
};
extern "C" const unsigned char data_10028e18[];

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_0327f58c(void* object, unsigned flags);

extern "C" void fn_021310f8(Opaque_021310f8* object, unsigned flags) {
    if (object) {
        object->vtable = data_10028e18;
        fn_0378da14(object->handle);
        fn_0327f58c(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" unsigned data_104a0cec;

extern "C" float data_104a0cf0;

extern "C" float data_104a0cf4;

extern "C" unsigned data_104a0cf8;

extern "C" const float data_10028ce0;

extern "C" const float data_10028ce4;

extern "C" void fn_021313d4() {
    data_104a0cec = 0;
    data_104a0cf0 = data_10028ce0;
    data_104a0cf4 = data_10028ce4;
    data_104a0cf8 = 0x8004efu;
}

extern "C" bool fn_0213141c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02131428(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02131434(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02131440(void* p) { return false; }

extern "C" bool fn_02131448(void* p) { return false; }

extern "C" void* fn_021314b4(void* p) { return (char*)p + 16; }
