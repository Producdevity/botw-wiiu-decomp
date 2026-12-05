#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/buffered_safe_string.h"
#include "botw/lookup_payload.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_032b6508(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_032b655c(void* p) { return true; }

extern "C" bool fn_032b674c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032b6758(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032b6764(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032b6770(void* p) { return false; }

extern "C" bool fn_032b6778(void* p) { return false; }

extern "C" bool fn_032b6780(void* p) { return true; }

extern "C" bool fn_032b6788(void* p) { return false; }

extern "C" bool fn_032b6790(void* p) { return false; }

extern "C" bool fn_032b6798(void* p) { return true; }

extern "C" void* fn_032b67a4(void*, void*) { return 0; }

extern "C" int fn_032b67ac(const void*) { return 0; }

extern "C" bool fn_032b67b4(void* p) { return true; }

extern "C" void* fn_032b67bc(const void*) { return 0; }

extern "C" bool fn_032b67c4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032b67d8(void*) {}

extern "C" void* fn_032b67dc(const void*, unsigned int) { return 0; }

extern "C" bool fn_032b6994(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fd90, data_10492c98, data_102a5b8c, Token,
                            data_10485ed4, data_10486d3c, data_102a5b6c, Token, data_10485ed0,
                            data_10486d38, data_102a5b5c);

extern "C" bool fn_032b699c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_032b6a58(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_032b6a6c(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" BufferedSafeString* fn_032b6b40(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_032b6c14(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_032b6cd4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_032b6d28(void* p) { return true; }

extern "C" bool fn_032b8210(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_032b8254(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032b8260(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032b826c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032b8278(void* p) { return false; }

extern "C" bool fn_032b8280(void* p) { return false; }

extern "C" bool fn_032b8288(void* p) { return true; }

extern "C" bool fn_032b8290(void* p) { return false; }

extern "C" bool fn_032b8298(void* p) { return false; }

extern "C" bool fn_032b82a0(void* p) { return true; }

extern "C" void* fn_032b82ac(void*, void*) { return 0; }

extern "C" int fn_032b82b4(const void*) { return 0; }

extern "C" bool fn_032b82bc(void* p) { return true; }

extern "C" void* fn_032b82c4(const void*) { return 0; }

extern "C" bool fn_032b82cc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032b82e0(void*) {}

extern "C" void* fn_032b82e4(const void*, unsigned int) { return 0; }

extern "C" bool fn_032b862c(void*, const void*) { return true; }
