#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_02327f0c(void* p) { return (char*)p + 84; }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02328130(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" void fn_0232b728(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_0232b73c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0232b810(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0232b8e4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0232b8f8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_0232b93c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0232b948(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0232b954(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0232b960(void* p) { return false; }

extern "C" bool fn_0232b968(void* p) { return false; }

extern "C" bool fn_0232b970(void* p) { return true; }

extern "C" bool fn_0232b978(void* p) { return false; }

extern "C" bool fn_0232b980(void* p) { return false; }

extern "C" bool fn_0232b988(void* p) { return true; }

extern "C" void* fn_0232b994(void*, void*) { return 0; }

extern "C" int fn_0232b99c(const void*) { return 0; }

extern "C" bool fn_0232b9a4(void* p) { return true; }

extern "C" void* fn_0232b9ac(const void*) { return 0; }

extern "C" bool fn_0232b9b4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0232b9c8(void*) {}

extern "C" void* fn_0232b9cc(const void*, unsigned int) { return 0; }

extern "C" bool fn_0232bd14(void*, const void*) { return true; }

extern "C" BufferedSafeString* fn_0232be04(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0232bed8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489e28, data_10489e2c, data_10086748, Token,
                            data_10485ed4, data_10486d3c, data_10086658, Token, data_10485ed0,
                            data_10486d38, data_10086648);

extern "C" bool fn_0232beec(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
