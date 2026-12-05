#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" int fn_0341d648(void* p) { return 32; }

extern "C" int fn_0341d650(void* p) { return 4; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10492650, data_10493c10, data_102c112c, Pointer,
                            data_10485f08, data_1048b0d8, data_102c111c, Pointer, data_10485eec,
                            data_104868ec, data_102c10dc, Pointer, data_10485ee8, data_10486a8c,
                            data_102c0e84);

extern "C" bool fn_0341d754(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_0341d850(void* object, int value) {
    *(int*)((char*)object + 32) = value;
    *(int*)((char*)object + 36) = value + 16;
}

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_0341d90c(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

struct Opaque_0341d94c;

extern "C" {
extern Opaque_0341d94c* data_1046f578;
}

extern "C" Opaque_0341d94c* fn_0341d94c(void) { return data_1046f578; }

extern "C" {
extern unsigned char data_1046f58a;
}

extern "C" unsigned char fn_0341d958(void) { return data_1046f58a; }

extern "C" {
extern unsigned char data_1046f58b;
}

extern "C" unsigned char fn_0341d964(void) { return data_1046f58b; }

extern "C" {
extern unsigned char data_1046f58c;
}

extern "C" unsigned char fn_0341d970(void) { return data_1046f58c; }

extern "C" void fn_0341d97c() {}

extern "C" {
extern unsigned char data_1046f588;
}

extern "C" unsigned char fn_0341d980(void) { return data_1046f588; }

struct Opaque_0341d98c;

extern "C" {
extern Opaque_0341d98c* data_1046f580;
}

extern "C" Opaque_0341d98c* fn_0341d98c(void) { return data_1046f580; }

extern "C" unsigned char data_105532cc[];

extern "C" void* fn_0341d998() { return data_105532cc; }

extern "C" void fn_034204f8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0342050c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03420520(BufferedSafeString* self, const SafeString* other) {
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
