#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023a8f90(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_023a8fe4(void* p) { return true; }

extern "C" unsigned char data_1009c284[];

extern "C" unsigned char data_1009c27c[];

extern "C" unsigned char data_1009c274[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9d18(const void*, void*, const void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" void fn_023a908c(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_1009c27c;
            key.string = (const char*)data_1009c284;
            key_ref = &key;
            fn_030e9d18(self, (char*)self + 16, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9d18(self, (char*)self + 20, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1009c274;
    }
    last_ref = key_ref;
    fn_030e9aa8(self, (char*)self + 24, last_ref);
}

extern "C" unsigned data_104bfbc4;

extern "C" float data_104bfbc8;

extern "C" float data_104bfbcc;

extern "C" unsigned data_104bfbd0;

extern "C" const float data_1009c28c;

extern "C" const float data_1009c290;

extern "C" void fn_023a9120() {
    data_104bfbc4 = 0;
    data_104bfbc8 = data_1009c28c;
    data_104bfbcc = data_1009c290;
    data_104bfbd0 = 0x8004efu;
}

extern "C" bool fn_023a9160(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023a916c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023a9178(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023a9184(void* p) { return false; }

extern "C" bool fn_023a918c(void* p) { return false; }

extern "C" bool fn_023a9194(void* p) { return true; }

extern "C" bool fn_023a919c(void* p) { return false; }

extern "C" bool fn_023a91a4(void* p) { return false; }

extern "C" bool fn_023a91ac(void* p) { return true; }

extern "C" void* fn_023a91b8(void*, void*) { return 0; }

extern "C" int fn_023a91c0(const void*) { return 0; }

extern "C" bool fn_023a91c8(void* p) { return true; }

extern "C" void* fn_023a91d0(const void*) { return 0; }

extern "C" bool fn_023a91d8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023a91ec(void*) {}

extern "C" void* fn_023a91f0(const void*, unsigned int) { return 0; }

extern "C" bool fn_023a91f8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a54c, data_1048a550, data_1009c264, Token,
                            data_10485ed4, data_10486d3c, data_1009c254, Token, data_10485ed0,
                            data_10486d38, data_1009c244);

extern "C" bool fn_023a9200(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
