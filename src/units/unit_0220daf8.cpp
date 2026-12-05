#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0220d994(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0220d9e8(void* p) { return true; }

extern "C" void fn_0220d9f0(void* p) { *((unsigned char*)p + 11) |= 4; }

extern "C" unsigned char data_10054660[];

extern "C" unsigned char data_10054658[];

extern "C" unsigned char data_1005466c[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" void fn_0220da64(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_10054658;
            key.string = (const char*)data_10054660;
            key_ref = &key;
            fn_030e9b44(self, (char*)self + 16, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9b44(self, (char*)self + 20, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1005466c;
    }
    last_ref = key_ref;
    fn_030e9b44(self, (char*)self + 24, last_ref);
}

extern "C" bool fn_0220db4c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0220db58(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0220db64(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0220db70(void* p) { return false; }

extern "C" bool fn_0220db78(void* p) { return false; }

extern "C" bool fn_0220db80(void* p) { return true; }

extern "C" bool fn_0220db88(void* p) { return false; }

extern "C" bool fn_0220db90(void* p) { return false; }

extern "C" bool fn_0220db98(void* p) { return true; }

extern "C" void* fn_0220dba4(void*, void*) { return 0; }

extern "C" int fn_0220dbac(const void*) { return 0; }

extern "C" bool fn_0220dbb4(void* p) { return true; }

extern "C" void* fn_0220dbbc(const void*) { return 0; }

extern "C" bool fn_0220dbc4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0220dbd8(void*) {}

extern "C" void* fn_0220dbdc(const void*, unsigned int) { return 0; }

extern "C" bool fn_0220dbe4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488b80, data_10488b84, data_10054648, Token,
                            data_10485ed4, data_10486d3c, data_10054638, Token, data_10485ed0,
                            data_10486d38, data_10054628);

extern "C" bool fn_0220dbec(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
