#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0221b7ac(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0221b800(void* p) { return true; }

extern "C" void fn_02b54174(void* owner);

extern "C" void fn_02b542b8(void* owner);

extern "C" void fn_02b54b50(void* owner);

namespace {
struct OwnerFlagGate {
    void* owner;
    char unknown_4[0x14];
    unsigned char* flag;
};
} // namespace

extern "C" void fn_0221b898(void* object) {
    void* owner = static_cast<OwnerFlagGate*>(object)->owner;
    fn_02b54174(owner);
    fn_02b542b8(owner);
    if (*static_cast<OwnerFlagGate*>(object)->flag != 0) {
        fn_02b54b50(owner);
    }
}

extern "C" unsigned char data_10058524[];

extern "C" unsigned char data_10058518[];

extern "C" unsigned char data_10058530[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" bool fn_030e9d18(const void*, void*, const void*);

extern "C" void fn_0221b8f4(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_10058518;
            key.string = (const char*)data_10058524;
            key_ref = &key;
            fn_030e9b44(self, (char*)self + 16, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9d18(self, (char*)self + 20, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10058530;
    }
    last_ref = key_ref;
    fn_030e9d18(self, (char*)self + 24, last_ref);
}

extern "C" bool fn_0221bbb0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0221bbbc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0221bbc8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0221bbd4(void* p) { return false; }

extern "C" bool fn_0221bbdc(void* p) { return false; }

extern "C" bool fn_0221bbe4(void* p) { return true; }

extern "C" bool fn_0221bbec(void* p) { return false; }

extern "C" bool fn_0221bbf4(void* p) { return false; }

extern "C" bool fn_0221bbfc(void* p) { return true; }

extern "C" void* fn_0221bc08(void*, void*) { return 0; }

extern "C" int fn_0221bc10(const void*) { return 0; }

extern "C" bool fn_0221bc18(void* p) { return true; }

extern "C" void* fn_0221bc20(const void*) { return 0; }

extern "C" bool fn_0221bc28(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0221bc3c(void*) {}

extern "C" void* fn_0221bc40(const void*, unsigned int) { return 0; }

extern "C" bool fn_0221bc48(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488d48, data_10488d4c, data_10058508, Token,
                            data_10485ed4, data_10486d3c, data_100584f8, Token, data_10485ed0,
                            data_10486d38, data_100584e8);

extern "C" bool fn_0221bc50(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
