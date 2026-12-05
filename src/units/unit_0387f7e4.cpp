#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_0387cfb0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0387cfc4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0387cfd8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0387d0ac(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_0387d194(void* storage) {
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

extern "C" void fn_030bb668(void*);

extern "C" void fn_030bb69c(void*);

extern "C" float fn_03c6fd44(void*, void*);

namespace {
struct Vec3 {
    float x;
    float y;
    float z;
};
struct Owner {
    char padding_0[0x10];
    char area;
    char padding_11[0xB];
    unsigned char limited;
    char padding_1d[3];
    float limit;
    signed char hasPoint;
    char padding_25[3];
    Vec3 point;
    char lock;
};
} // namespace

extern "C" void fn_0387db04(void* object, void* position) {
    void* lock = &((Owner*)object)->lock;
    fn_030bb668(lock);
    if ((((Owner*)object)->limited == 0) ||
        !(fn_03c6fd44(&((Owner*)object)->area, position) < ((Owner*)object)->limit)) {
        ((Owner*)object)->hasPoint = 1;
        ((Owner*)object)->point.x = ((Vec3*)position)->x;
        ((Owner*)object)->point.y = ((Vec3*)position)->y;
        ((Owner*)object)->point.z = ((Vec3*)position)->z;
    }
    fn_030bb69c(lock);
}

extern "C" unsigned data_1058cf2c;

extern "C" float data_1058cf30;

extern "C" float data_1058cf34;

extern "C" unsigned data_1058cf38;

extern "C" const float data_1032b5f0;

extern "C" const float data_1032b5f4;

extern "C" void fn_0387f7e4() {
    data_1058cf2c = 0;
    data_1058cf30 = data_1032b5f0;
    data_1058cf34 = data_1032b5f4;
    data_1058cf38 = 0x8004efu;
}

extern "C" bool fn_0387f8ac(void* p) { return true; }
