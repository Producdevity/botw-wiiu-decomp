#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_029b8e68(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_029b8e7c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_029b8f50(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_029b9024(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_029b995c(void*, const void*);

extern "C" unsigned char data_1017b884[];

extern "C" void* fn_029b9038(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_029b995c(storage, a);
    *(const void**)((char*)storage + 16) = data_1017b884;
    *(unsigned*)((char*)storage + 28) = 0;
    return storage;
}

extern "C" void fn_029b99c0(void* object, unsigned flags);

extern "C" void fn_029b90a4(void* object, unsigned flags) {
    teardown::destroy<fn_029b99c0, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_029b9a24(void*);

extern "C" void fn_030ff7a8(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1017b860;

namespace {
struct SubobjectOwner {
    unsigned char unknown_0[0x1C];
    unsigned char member[1];
};

struct Registration {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_029b9108(void* object) {
    Registration registration;

    fn_029b9a24(object);
    registration.second = &data_10263910;
    registration.first = &data_1017b860;
    fn_030ff7a8(object, static_cast<SubobjectOwner*>(object)->member, &registration.first);
}
