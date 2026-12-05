#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_020c82e8(void* p) { return true; }

extern "C" void fn_02357290(void* object, unsigned flags);

extern "C" void fn_020c8390(void* object, unsigned flags) {
    teardown::destroy<fn_02357290, 0, 0>(object, flags);
}

extern "C" unsigned char data_100182f0[];

extern "C" unsigned char data_10018304[];

extern "C" unsigned char data_100182d4[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02357398(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" bool fn_030e9d18(const void*, void*, const void*);

extern "C" void fn_030ea23c(void*, void*, void*);

extern "C" void fn_020c88b4(void* self) {
    SafeString key;
    if (true) {
        if (true) {
            fn_02357398(self);
            key.vtable = &data_10263910;
            key.string = (const char*)data_100182f0;
            fn_030e9be0(self, (char*)self + 52, &key);
            key.vtable = &data_10263910;
            key.string = (const char*)data_10018304;
        }
        fn_030e9d18(self, (char*)self + 56, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100182f0;
        key.string = (const char*)data_100182d4;
    }
    fn_030ea23c(self, (char*)self + 60, &key);
}

extern "C" bool fn_020c89a4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020c89b0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020c89bc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020c89c8(void* p) { return false; }

extern "C" bool fn_020c89d0(void* p) { return false; }

extern "C" bool fn_020c89d8(void* p) { return true; }

extern "C" bool fn_020c89e0(void* p) { return false; }

extern "C" bool fn_020c89e8(void* p) { return false; }

extern "C" bool fn_020c89f0(void* p) { return true; }

extern "C" void* fn_020c89fc(void*, void*) { return 0; }

extern "C" int fn_020c8a04(const void*) { return 0; }

extern "C" bool fn_020c8a0c(void* p) { return true; }

extern "C" void* fn_020c8a14(const void*) { return 0; }

extern "C" bool fn_020c8a1c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020c8a30(void*) {}

extern "C" void* fn_020c8a34(const void*, unsigned int) { return 0; }

extern "C" bool fn_020c8a3c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104874d4, data_104874d0, data_100182a8, Pointer,
                            data_10487364, data_10487368, data_10018298, Pointer, data_1048735c,
                            data_10487360, data_10018288, Token, data_10485ed4, data_10486d3c,
                            data_10018278, Token, data_10485ed0, data_10486d38, data_10018268);

extern "C" bool fn_020c8a44(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
