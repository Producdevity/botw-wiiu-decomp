#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023664d4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void fn_02366528(void* context);

extern "C" int fn_02366668(void* context) {
    fn_02366528(context);
    return true;
}

extern "C" unsigned char data_10090360[];

extern "C" unsigned char data_1009036c[];

extern "C" unsigned char data_10090358[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" void fn_02366864(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_1009036c;
            key.string = (const char*)data_10090360;
            key_ref = &key;
            fn_030e9b44(self, (char*)self + 16, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9b44(self, (char*)self + 20, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10090358;
    }
    last_ref = key_ref;
    fn_030e9aa8(self, (char*)self + 24, last_ref);
}

extern "C" unsigned data_104bbf48;

extern "C" float data_104bbf4c;

extern "C" float data_104bbf50;

extern "C" unsigned data_104bbf54;

extern "C" const float data_10090378;

extern "C" const float data_1009037c;

extern "C" void fn_023668f8() {
    data_104bbf48 = 0;
    data_104bbf4c = data_10090378;
    data_104bbf50 = data_1009037c;
    data_104bbf54 = 0x8004efu;
}

extern "C" bool fn_02366938(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02366944(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02366950(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0236695c(void* p) { return false; }

extern "C" bool fn_02366964(void* p) { return false; }

extern "C" bool fn_0236696c(void* p) { return true; }

extern "C" bool fn_02366974(void* p) { return false; }

extern "C" bool fn_0236697c(void* p) { return false; }

extern "C" bool fn_02366984(void* p) { return true; }

extern "C" void* fn_02366990(void*, void*) { return 0; }

extern "C" int fn_02366998(const void*) { return 0; }

extern "C" bool fn_023669a0(void* p) { return true; }

extern "C" void* fn_023669a8(const void*) { return 0; }

extern "C" bool fn_023669b0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023669c4(void*) {}

extern "C" void* fn_023669c8(const void*, unsigned int) { return 0; }

extern "C" bool fn_023669d0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a160, data_1048a164, data_10090330, Token,
                            data_10485ed4, data_10486d3c, data_10090320, Token, data_10485ed0,
                            data_10486d38, data_10090310);

extern "C" bool fn_023669d8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
