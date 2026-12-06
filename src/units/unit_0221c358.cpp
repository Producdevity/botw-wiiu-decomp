#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0370d910(void*, void*, void*, int);

extern "C" void fn_0370e02c(void*);

namespace {
struct Owner {
    unsigned char unknown_0[916];
    void* queue;
};
} // namespace

extern "C" void fn_0221c254(void** handle) {
    int index = 1;
    int remaining = 2;
    do {
        fn_0370d910(((Owner*)*handle)->queue, (void*)index, 0, 1);
        remaining -= 1;
        index += 1;
    } while (remaining != 0);
    fn_0370e02c(((Owner*)*handle)->queue);
}

extern "C" unsigned char data_100587b0[];

extern "C" unsigned char data_100587bc[];

extern "C" unsigned char data_100587cc[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" void fn_0221c2c4(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_100587bc;
            key.string = (const char*)data_100587b0;
            key_ref = &key;
            fn_030e9aa8(self, (char*)self + 16, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9aa8(self, (char*)self + 24, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100587cc;
    }
    last_ref = key_ref;
    fn_030e9aa8(self, (char*)self + 32, last_ref);
}

extern "C" unsigned data_104ad718;

extern "C" float data_104ad71c;

extern "C" float data_104ad720;

extern "C" unsigned data_104ad724;

extern "C" const float data_100587dc;

extern "C" const float data_100587e0;

extern "C" void fn_0221c358() {
    data_104ad718 = 0;
    data_104ad71c = data_100587dc;
    data_104ad720 = data_100587e0;
    data_104ad724 = 0x8004efu;
}

extern "C" bool fn_0221c398(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0221c3a4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0221c3b0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0221c3bc(void* p) { return false; }

extern "C" bool fn_0221c3c4(void* p) { return false; }

extern "C" bool fn_0221c3cc(void* p) { return true; }

extern "C" bool fn_0221c3d4(void* p) { return false; }

extern "C" bool fn_0221c3dc(void* p) { return false; }

extern "C" bool fn_0221c3e4(void* p) { return true; }

extern "C" void* fn_0221c3f0(void*, void*) { return 0; }

extern "C" int fn_0221c3f8(const void*) { return 0; }

extern "C" bool fn_0221c400(void* p) { return true; }

extern "C" void* fn_0221c408(const void*) { return 0; }

extern "C" bool fn_0221c410(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0221c424(void*) {}

extern "C" void* fn_0221c428(const void*, unsigned int) { return 0; }

extern "C" bool fn_0221c430(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488d74, data_10488d78, data_100587a0, Token,
                            data_10485ed4, data_10486d3c, data_10058790, Token, data_10485ed0,
                            data_10486d38, data_10058780);

extern "C" bool fn_0221c438(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
