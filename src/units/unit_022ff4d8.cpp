#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022ff310(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_022ff364(void* p) { return true; }

extern "C" unsigned char data_1007db5c[];

extern "C" unsigned char data_1007db54[];

extern "C" unsigned char data_1007db6c[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9d18(const void*, void*, const void*);

extern "C" void fn_022ff444(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_1007db54;
            key.string = (const char*)data_1007db5c;
            key_ref = &key;
            fn_030e9d18(self, (char*)self + 16, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9d18(self, (char*)self + 20, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1007db6c;
    }
    last_ref = key_ref;
    fn_030e9d18(self, (char*)self + 24, last_ref);
}

extern "C" unsigned data_104b61e4;

extern "C" float data_104b61e8;

extern "C" float data_104b61ec;

extern "C" unsigned data_104b61f0;

extern "C" const float data_1007db80;

extern "C" const float data_1007db84;

extern "C" void fn_022ff4d8() {
    data_104b61e4 = 0;
    data_104b61e8 = data_1007db80;
    data_104b61ec = data_1007db84;
    data_104b61f0 = 0x8004efu;
}

extern "C" bool fn_022ff518(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022ff524(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022ff530(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022ff53c(void* p) { return false; }

extern "C" bool fn_022ff544(void* p) { return false; }

extern "C" bool fn_022ff54c(void* p) { return true; }

extern "C" bool fn_022ff554(void* p) { return false; }

extern "C" bool fn_022ff55c(void* p) { return false; }

extern "C" bool fn_022ff564(void* p) { return true; }

extern "C" void* fn_022ff570(void*, void*) { return 0; }

extern "C" int fn_022ff578(const void*) { return 0; }

extern "C" bool fn_022ff580(void* p) { return true; }

extern "C" void* fn_022ff588(const void*) { return 0; }

extern "C" bool fn_022ff590(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022ff5a4(void*) {}

extern "C" void* fn_022ff5a8(const void*, unsigned int) { return 0; }

extern "C" bool fn_022ff5b0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489b24, data_10489b28, data_1007db40, Token,
                            data_10485ed4, data_10486d3c, data_1007db30, Token, data_10485ed0,
                            data_10486d38, data_1007db20);

extern "C" bool fn_022ff5b8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
