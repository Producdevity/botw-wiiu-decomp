#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" bool fn_03839c10(void* p) { return false; }

extern "C" int data_1047c6e8[];

extern "C" int fn_0383a380(char* self) {
    unsigned index = *(unsigned*)(self + 364);
    if (index < 8)
        return data_1047c6e8[index];
    return 0;
}

extern "C" int fn_0383a3a0(void* object, int value, int index) {
    return (*(int*)(*(char**)((char*)object + 352) + (value << 2))) + index;
}

typedef int s32;

namespace {
struct Entry {
    s32 value;
    void* const* vtable;
    unsigned char unknown_8[0x44];
};

struct Table {
    unsigned char unknown_0[0x15C];
    Entry* entries;
};
} // namespace

extern "C" s32 fn_0383a3b4(void* table, s32 index) {
    Entry* entry = ((Table*)table)->entries + index;
    void* const* vtable = entry->vtable;
    ((s32 (*)(void*))vtable[7])(entry);
    return entry->value;
}

extern "C" unsigned fn_0383a3fc(void* p) { return *(unsigned*)((char*)p + 344); }

extern "C" void fn_0383d964(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0383d978(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0383d98c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0383d9a0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0383d9b4(BufferedSafeString* self, const SafeString* other) {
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
