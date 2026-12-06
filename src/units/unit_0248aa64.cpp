#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" bool fn_02484e28(void* p) { return true; }

extern "C" void fn_02485870(void* object) { *(unsigned short*)((char*)object + 24) = 0; }

extern "C" int fn_02e18180(int);

extern "C" int fn_02e18190(int);

extern "C" int fn_02e181a0(int);

extern "C" int fn_02e181b0(int);

extern "C" int fn_02485dd8() {
    int count = 0;
    if (fn_02e181b0(0) != 0) {
        count = 1;
    }
    if (fn_02e181a0(0) != 0) {
        count += 1;
    }
    if (fn_02e18190(0) != 0) {
        count += 1;
    }
    if (fn_02e18180(0) != 0) {
        count += 1;
    }
    return count;
}

extern "C" int fn_02e17844(int);

extern "C" int fn_02e17854(int);

extern "C" int fn_02e17864(int);

extern "C" int fn_02e17874(int);

extern "C" int fn_024865a8() {
    int count = 0;
    if (fn_02e17874(0) != 0) {
        count = 1;
    }
    if (fn_02e17864(0) != 0) {
        count += 1;
    }
    if (fn_02e17854(0) != 0) {
        count += 1;
    }
    if (fn_02e17844(0) != 0) {
        count += 1;
    }
    return count;
}

typedef unsigned int u32;

extern "C" void fn_0248751c(void*, int);

namespace {
struct Object {
    char unknown_0[0xF00];
    u32 flags;
};
} // namespace

extern "C" void fn_024875dc(void* object) {
    if ((((Object*)object)->flags >> 4) & 1) {
        fn_0248751c(object, 0);
    }
    if ((((Object*)object)->flags >> 5) & 1) {
        fn_0248751c(object, 1);
    }
}

extern "C" void fn_030b0cb8(unsigned int* destination, const unsigned int* source);

extern "C" void fn_02488fc8(char* value, const unsigned int* index) {
    fn_030b0cb8((unsigned int*)(value + 6364), index);
}

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_0248b5cc(void* storage) {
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

extern "C" void fn_0248b72c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0248b740(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0248b754(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0248b828(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_0248b930(void* p) { return false; }

extern "C" bool fn_0248b93c(void* p) { return false; }

extern "C" bool fn_0248b944(void* p) { return false; }

extern "C" bool fn_0248b954(void* p) { return false; }

extern "C" const float data_100c21b0;

extern "C" float fn_0248ba4c(void* p) { return data_100c21b0; }
