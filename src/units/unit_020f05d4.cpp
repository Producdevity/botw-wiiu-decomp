#include "botw/safe_string.h"
#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_020f053c() {}

extern "C" unsigned char data_1001e174[];

extern "C" unsigned char data_1001e194[];

extern "C" unsigned char data_1001e180[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" void fn_020f0540(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_1001e194;
            key.string = (const char*)data_1001e174;
            key_ref = &key;
            fn_030e9b44(self, (char*)self + 16, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9b44(self, (char*)self + 20, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1001e180;
    }
    last_ref = key_ref;
    fn_030e9aa8(self, (char*)self + 24, last_ref);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_020f08e4(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0200bfcc((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_020f09b8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_020f09cc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020f09d8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020f09e4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020f09f0(void* p) { return false; }

extern "C" bool fn_020f09f8(void* p) { return false; }

extern "C" bool fn_020f0a00(void* p) { return true; }

extern "C" bool fn_020f0a08(void* p) { return false; }

extern "C" bool fn_020f0a10(void* p) { return false; }

extern "C" bool fn_020f0a18(void* p) { return true; }

extern "C" void* fn_020f0a24(void*, void*) { return 0; }

extern "C" int fn_020f0a2c(const void*) { return 0; }

extern "C" bool fn_020f0a34(void* p) { return true; }

extern "C" void* fn_020f0a3c(const void*) { return 0; }

extern "C" bool fn_020f0a44(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020f0a58(void*) {}

extern "C" void* fn_020f0a5c(const void*, unsigned int) { return 0; }

extern "C" bool fn_020f0a64(void*, const void*) { return true; }

extern "C" void* fn_020f0a6c(void* p) { return (char*)p + 16; }

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_020f0a74(void* object, unsigned flags) {
    if (object) {
        unsigned char* bytes = static_cast<unsigned char*>(object);
        void* handle = bytes + 0x10;
        fn_0378da14(bytes + 0x1c);
        fn_0378da14(handle);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487708, data_1048770c, data_1001e118, Token,
                            data_10485ed4, data_10486d3c, data_1001e060, Token, data_10485ed0,
                            data_10486d38, data_1001e050);

extern "C" bool fn_020f0ad8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
