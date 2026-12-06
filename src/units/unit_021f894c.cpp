#include "botw/ghs_intrinsics.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_1004f96c[];

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0362aee8(void*, void*);

extern "C" void fn_0362b074(void*, int);

extern "C" void fn_021f84ec(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        (*(const void**)((char*)object + 12)) = data_1004f96c;
        fn_0362aee8((char*)object + 32, 0);
        fn_0362b074((char*)object + 32, 2);
        fn_030eb73c((char*)object + 4, 2);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" unsigned char data_1004f954[];

extern "C" unsigned char data_1004f94c[];

extern "C" unsigned char data_1004f95c[];

extern "C" unsigned char data_1004f948[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_030e9c7c(void*, void*, void*);

struct Fn021f8898Self {
    unsigned char unknown_0[16];
    void* params[4];
};

extern "C" void fn_021f8898(Fn021f8898Self* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_1004f954;
    if (true) {
        fn_030e9be0(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1004f94c;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1004f95c;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1004f948;
    }
    fn_030e9c7c(self, &self->params[3], &key);
}

extern "C" bool fn_021f89c0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021f89cc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021f89d8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021f89e4(void* p) { return false; }

extern "C" bool fn_021f89ec(void* p) { return true; }

extern "C" bool fn_021f89f4(void* p) { return false; }

extern "C" bool fn_021f89fc(void* p) { return false; }

extern "C" void* fn_021f8a08(void*, void*) { return 0; }

extern "C" int fn_021f8a10(const void*) { return 0; }

extern "C" bool fn_021f8a18(void* p) { return true; }

extern "C" void* fn_021f8a20(const void*) { return 0; }

extern "C" bool fn_021f8a28(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021f8a3c(void*) {}

extern "C" void* fn_021f8a40(const void*, unsigned int) { return 0; }

extern "C" bool fn_021f8a48(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104889bc, data_104889b8, data_1004f938, Token,
                            data_10485ed4, data_10486d3c, data_1004f928, Token, data_10485ed0,
                            data_10486d38, data_1004f918);

extern "C" bool fn_021f8a50(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" bool fn_021f8b14(void* p) { return true; }
