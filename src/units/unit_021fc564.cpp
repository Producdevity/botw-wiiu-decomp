#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021fc400(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021fc454(void* p) { return true; }

extern "C" void fn_021fc45c(void* p) { *((unsigned char*)p + 11) |= 4; }

extern "C" unsigned char data_100506e4[];

extern "C" unsigned char data_100506dc[];

extern "C" unsigned char data_100506f0[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" void fn_021fc4d0(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_100506dc;
            key.string = (const char*)data_100506e4;
            key_ref = &key;
            fn_030e9b44(self, (char*)self + 16, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9b44(self, (char*)self + 20, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100506f0;
    }
    last_ref = key_ref;
    fn_030e9b44(self, (char*)self + 24, last_ref);
}

extern "C" bool fn_021fc5b8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021fc5c4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021fc5d0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021fc5dc(void* p) { return false; }

extern "C" bool fn_021fc5e4(void* p) { return false; }

extern "C" bool fn_021fc5ec(void* p) { return true; }

extern "C" bool fn_021fc5f4(void* p) { return false; }

extern "C" bool fn_021fc5fc(void* p) { return false; }

extern "C" bool fn_021fc604(void* p) { return true; }

extern "C" void* fn_021fc610(void*, void*) { return 0; }

extern "C" int fn_021fc618(const void*) { return 0; }

extern "C" bool fn_021fc620(void* p) { return true; }

extern "C" void* fn_021fc628(const void*) { return 0; }

extern "C" bool fn_021fc630(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021fc644(void*) {}

extern "C" void* fn_021fc648(const void*, unsigned int) { return 0; }

extern "C" bool fn_021fc650(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488a10, data_10488a14, data_100506cc, Token,
                            data_10485ed4, data_10486d3c, data_100506bc, Token, data_10485ed0,
                            data_10486d38, data_100506ac);

extern "C" bool fn_021fc658(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
