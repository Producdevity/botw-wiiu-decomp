#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_024149ac(void* p) { return true; }

extern "C" unsigned char data_100ae10c[];

extern "C" unsigned char data_100ae114[];

extern "C" unsigned char data_100ae120[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" bool fn_030e9d18(const void*, void*, const void*);

extern "C" void fn_02414bb0(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_100ae114;
            key.string = (const char*)data_100ae10c;
            key_ref = &key;
            fn_030e9be0(self, (char*)self + 16, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9be0(self, (char*)self + 20, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100ae120;
    }
    last_ref = key_ref;
    fn_030e9d18(self, (char*)self + 24, last_ref);
}

extern "C" unsigned data_104c5cf0;

extern "C" float data_104c5cf4;

extern "C" float data_104c5cf8;

extern "C" unsigned data_104c5cfc;

extern "C" const float data_100ae12c;

extern "C" const float data_100ae130;

extern "C" void fn_02414c44() {
    data_104c5cf0 = 0;
    data_104c5cf4 = data_100ae12c;
    data_104c5cf8 = data_100ae130;
    data_104c5cfc = 0x8004efu;
}

extern "C" bool fn_02414c84(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02414c90(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02414c9c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02414ca8(void* p) { return false; }

extern "C" bool fn_02414cb0(void* p) { return false; }

extern "C" bool fn_02414cb8(void* p) { return true; }

extern "C" bool fn_02414cc0(void* p) { return false; }

extern "C" bool fn_02414cc8(void* p) { return false; }

extern "C" bool fn_02414cd0(void* p) { return true; }

extern "C" void* fn_02414cdc(void*, void*) { return 0; }

extern "C" int fn_02414ce4(const void*) { return 0; }

extern "C" bool fn_02414cec(void* p) { return true; }

extern "C" void* fn_02414cf4(const void*) { return 0; }

extern "C" bool fn_02414cfc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02414d10(void*) {}

extern "C" void* fn_02414d14(const void*, unsigned int) { return 0; }

extern "C" bool fn_02414d1c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ab04, data_1048ab08, data_100ae0e8, Token,
                            data_10485ed4, data_10486d3c, data_100ae0d8, Token, data_10485ed0,
                            data_10486d38, data_100ae0c8);

extern "C" bool fn_02414d24(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
