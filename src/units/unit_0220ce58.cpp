#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0220cbd8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0220cc2c(void* p) { return true; }

extern "C" unsigned char data_10054204[];

extern "C" unsigned char data_100541e4[];

extern "C" unsigned char data_100541ec[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" void fn_0220cdc4(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_100541e4;
            key.string = (const char*)data_10054204;
            key_ref = &key;
            fn_030e9b44(self, (char*)self + 16, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9aa8(self, (char*)self + 20, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100541ec;
    }
    last_ref = key_ref;
    fn_030ea284(self, (char*)self + 28, last_ref);
}

extern "C" unsigned data_104aca40;

extern "C" float data_104aca44;

extern "C" float data_104aca48;

extern "C" unsigned data_104aca4c;

extern "C" const float data_10054214;

extern "C" const float data_10054218;

extern "C" void fn_0220ce58() {
    data_104aca40 = 0;
    data_104aca44 = data_10054214;
    data_104aca48 = data_10054218;
    data_104aca4c = 0x8004efu;
}

extern "C" bool fn_0220ce98(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0220cea4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0220ceb0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0220cebc(void* p) { return false; }

extern "C" bool fn_0220cec4(void* p) { return false; }

extern "C" bool fn_0220cecc(void* p) { return true; }

extern "C" bool fn_0220ced4(void* p) { return false; }

extern "C" bool fn_0220cedc(void* p) { return false; }

extern "C" bool fn_0220cee4(void* p) { return true; }

extern "C" void* fn_0220cef0(void*, void*) { return 0; }

extern "C" int fn_0220cef8(const void*) { return 0; }

extern "C" bool fn_0220cf00(void* p) { return true; }

extern "C" void* fn_0220cf08(const void*) { return 0; }

extern "C" bool fn_0220cf10(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0220cf24(void*) {}

extern "C" void* fn_0220cf28(const void*, unsigned int) { return 0; }

extern "C" bool fn_0220cf30(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488b60, data_10488b64, data_100541c4, Token,
                            data_10485ed4, data_10486d3c, data_100541b4, Token, data_10485ed0,
                            data_10486d38, data_100541a4);

extern "C" bool fn_0220cf38(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
