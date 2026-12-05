#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_100591a4;

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0221dc64(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(52);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = &data_100591a4;
    void* member = (char*)storage + 16;
    if (!member) {
        member = fn_0308e578(36);
        if (!member)
            return storage;
    }
    {
        *(unsigned*)((char*)member + 0) = 0;
        *(unsigned*)((char*)member + 4) = 0;
        *(unsigned*)((char*)member + 8) = 0;
        *(unsigned*)((char*)member + 12) = 0;
        *(unsigned*)((char*)member + 16) = 0;
        *(unsigned*)((char*)member + 20) = 0;
        *(unsigned*)((char*)member + 24) = 0;
        *(unsigned*)((char*)member + 28) = 0;
        *(unsigned*)((char*)member + 32) = 0;
    }
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0221dd08(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0221dd5c(void* p) { return true; }

extern "C" void fn_0221dd64(void* p) { *((unsigned char*)p + 11) |= 4; }

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_0221e4d0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0221e5a4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0221e5b8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0221e5c4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0221e5d0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0221e5dc(void* p) { return false; }

extern "C" bool fn_0221e5e4(void* p) { return false; }

extern "C" bool fn_0221e5ec(void* p) { return true; }

extern "C" bool fn_0221e5f4(void* p) { return false; }

extern "C" bool fn_0221e5fc(void* p) { return false; }

extern "C" bool fn_0221e604(void* p) { return true; }

extern "C" void* fn_0221e610(void*, void*) { return 0; }

extern "C" int fn_0221e618(const void*) { return 0; }

extern "C" bool fn_0221e620(void* p) { return true; }

extern "C" void* fn_0221e628(const void*) { return 0; }

extern "C" bool fn_0221e630(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0221e644(void*) {}

extern "C" void* fn_0221e648(const void*, unsigned int) { return 0; }

extern "C" bool fn_0221e650(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488db0, data_10488dac, data_10059088, Token,
                            data_10485ed4, data_10486d3c, data_10059078, Token, data_10485ed0,
                            data_10486d38, data_10059068);

extern "C" bool fn_0221e658(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
