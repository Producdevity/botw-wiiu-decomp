#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_029bd988(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_029bda5c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029bda70(void* p) { return false; }

extern "C" bool fn_029bda78(void* p) { return false; }

extern "C" bool fn_029bda84(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_029ba35c(void*, const void*);

extern "C" unsigned char data_1017c684[];

extern "C" void* fn_029bda90(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(56);
        if (!storage)
            return storage;
    }
    fn_029ba35c(storage, arg);
    *(const void**)((char*)storage + 16) = data_1017c684;
    return storage;
}

extern "C" void fn_029ba440(void* object, unsigned flags);

extern "C" void fn_029bdaf4(void* object, unsigned flags) {
    teardown::destroy<fn_029ba440, 0, 0>(object, flags);
}

extern "C" bool fn_029bdb5c(void* p) { return false; }

extern "C" bool fn_029bdb64(void* p) { return false; }

extern "C" bool fn_029bdb70(void* p) { return true; }

extern "C" bool fn_029bec00(void* p) { return false; }

extern "C" bool fn_029bec08(void* p) { return false; }

extern "C" bool fn_029bec14(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3_IS(Chain, Pointer, data_1048eebc, data_1048eeb8, data_1017c758, Pointer,
                               data_1048eeb4, data_1048eeb0, data_1017c768, Pointer, data_10485ecc,
                               data_10487120, data_1017c6f8);

extern "C" bool fn_029bec98(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
