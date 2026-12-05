#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_021ce9e8(void* p) { return true; }

extern "C" unsigned char data_10045af8[];

extern "C" unsigned char data_10045b04[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_021ceae4(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10045af8;
        fn_030e9b44(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10045b04;
    }
    fn_030e9b44(self, (char*)self + 20, &key);
}

extern "C" unsigned data_104a9c34;

extern "C" float data_104a9c38;

extern "C" float data_104a9c3c;

extern "C" unsigned data_104a9c40;

extern "C" const float data_10045b10;

extern "C" const float data_10045b14;

extern "C" void fn_021ceb58() {
    data_104a9c34 = 0;
    data_104a9c38 = data_10045b10;
    data_104a9c3c = data_10045b14;
    data_104a9c40 = 0x8004efu;
}

extern "C" bool fn_021ceb98(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021ceba4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021cebb0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021cebbc(void* p) { return false; }

extern "C" bool fn_021cebc4(void* p) { return false; }

extern "C" bool fn_021cebcc(void* p) { return true; }

extern "C" bool fn_021cebd4(void* p) { return false; }

extern "C" bool fn_021cebdc(void* p) { return false; }

extern "C" bool fn_021cebe4(void* p) { return true; }

extern "C" void* fn_021cebf0(void*, void*) { return 0; }

extern "C" int fn_021cebf8(const void*) { return 0; }

extern "C" bool fn_021cec00(void* p) { return true; }

extern "C" void* fn_021cec08(const void*) { return 0; }

extern "C" bool fn_021cec10(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021cec24(void*) {}

extern "C" void* fn_021cec28(const void*, unsigned int) { return 0; }

extern "C" bool fn_021cec30(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488614, data_10488618, data_10045ad0, Token,
                            data_10485ed4, data_10486d3c, data_10045ac0, Token, data_10485ed0,
                            data_10486d38, data_10045ab0);

extern "C" bool fn_021cec38(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
