#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0227ed4c(void* p) { return true; }

namespace {
struct Vtable {
    char padding_0[0x43C];
    unsigned char* (*getFlag)(void*);
};

struct Target {
    char padding_0[0xE8];
    Vtable* vtable;
};
} // namespace

extern "C" void fn_037970d4(void*, void*);

extern "C" void fn_03797a04(void*, int, void*, void*);

extern "C" void fn_0227eee4(void** handle) {
    Target* target = (Target*)*handle;
    unsigned char* flag = target->vtable->getFlag(target);
    if (flag != 0 && *flag == 0) {
        fn_037970d4(*handle, 0);
        return;
    }
    fn_03797a04(*handle, 4, 0, 0);
}

extern "C" unsigned char data_1006bb8c[];

extern "C" unsigned char data_1006bb98[];

extern "C" unsigned char data_1006bb84[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" bool fn_030e9d18(const void*, void*, const void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" void fn_0227f458(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_1006bb98;
            key.string = (const char*)data_1006bb8c;
            key_ref = &key;
            fn_030e9b44(self, (char*)self + 16, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9d18(self, (char*)self + 20, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1006bb84;
    }
    last_ref = key_ref;
    fn_030e9aa8(self, (char*)self + 24, last_ref);
}

extern "C" bool fn_0227f5b4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0227f5c0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0227f5cc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0227f5d8(void* p) { return false; }

extern "C" bool fn_0227f5e0(void* p) { return false; }

extern "C" bool fn_0227f5e8(void* p) { return true; }

extern "C" bool fn_0227f5f0(void* p) { return false; }

extern "C" bool fn_0227f5f8(void* p) { return true; }

extern "C" void* fn_0227f604(void*, void*) { return 0; }

extern "C" int fn_0227f60c(const void*) { return 0; }

extern "C" bool fn_0227f614(void* p) { return true; }

extern "C" void* fn_0227f61c(const void*) { return 0; }

extern "C" bool fn_0227f624(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0227f638(void*) {}

extern "C" void* fn_0227f63c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0227f644(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489420, data_10489424, data_1006bb10, Token,
                            data_10485ed4, data_10486d3c, data_1006bb00, Token, data_10485ed0,
                            data_10486d38, data_1006baf0);

extern "C" bool fn_0227f64c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
