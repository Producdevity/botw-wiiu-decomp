#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_1006ca10[];

extern "C" unsigned char data_102c94ac[];

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0347339c(void*, int);

extern "C" void fn_0228567c(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        {
            const void* const table = data_1006ca10;
            (*(const void**)((char*)object + 12)) = table;
        }
        fn_0347339c((char*)object + 36, 2);
        {
            const void* const table2 = data_102c94ac;
            (*(const void**)((char*)object + 12)) = table2;
        }
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022857b4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02285808(void* p) { return true; }

extern "C" unsigned char data_1006caac[];

extern "C" unsigned char data_1006cac0[];

extern "C" unsigned char data_1006caa4[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" void fn_02285d18(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_1006cac0;
            key.string = (const char*)data_1006caac;
            key_ref = &key;
            fn_030e9be0(self, (char*)self + 16, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9be0(self, (char*)self + 20, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1006caa4;
    }
    last_ref = key_ref;
    fn_030e9aa8(self, (char*)self + 24, last_ref);
}

extern "C" unsigned data_104b28e0;

extern "C" float data_104b28e4;

extern "C" float data_104b28e8;

extern "C" unsigned data_104b28ec;

extern "C" const float data_1006cad0;

extern "C" const float data_1006cad4;

extern "C" void fn_02285dac() {
    data_104b28e0 = 0;
    data_104b28e4 = data_1006cad0;
    data_104b28e8 = data_1006cad4;
    data_104b28ec = 0x8004efu;
}

extern "C" bool fn_02285dec(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02285df8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02285e04(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02285e10(void* p) { return false; }

extern "C" bool fn_02285e18(void* p) { return false; }

extern "C" bool fn_02285e20(void* p) { return true; }

extern "C" bool fn_02285e28(void* p) { return false; }

extern "C" bool fn_02285e30(void* p) { return true; }

extern "C" void* fn_02285e3c(void*, void*) { return 0; }

extern "C" int fn_02285e44(const void*) { return 0; }

extern "C" bool fn_02285e4c(void* p) { return true; }

extern "C" void* fn_02285e54(const void*) { return 0; }

extern "C" bool fn_02285e5c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02285e70(void*) {}

extern "C" void* fn_02285e74(const void*, unsigned int) { return 0; }

extern "C" bool fn_02285e7c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489450, data_10489454, data_1006ca58, Token,
                            data_10485ed4, data_10486d3c, data_1006ca48, Token, data_10485ed0,
                            data_10486d38, data_1006ca38);

extern "C" bool fn_02285e84(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
