#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02a51578(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02a5164c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_02a51660(void* p) { return false; }

extern "C" bool fn_02a51668(void* p) { return false; }

extern "C" bool fn_02a51670(void* p) { return true; }

extern "C" bool fn_02a51678(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02a51684(void* storage) {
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

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a51788(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

typedef int s32;

namespace {
struct Object {
    char padding_0[0xC];
    void* const* vtable;
};
} // namespace

extern "C" s32 fn_02a517dc(void* object) {
    s32 result;

    result = 0;
    if (((s32 (*)())((Object*)object)->vtable[27])() != 0) {
        result = 1;
    }
    return result;
}

extern "C" unsigned char data_1018cb00[];

extern "C" unsigned char data_1018cb10[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0314b1c8(void*, void*, void*);

extern "C" void fn_02a518ac(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1018cb00;
        fn_0314b1c8(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1018cb10;
    }
    fn_0314b1c8(self, (char*)self + 24, &key);
}
