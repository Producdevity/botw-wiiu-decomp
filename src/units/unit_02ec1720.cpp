#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_02ead63c(int a0, int a1) {}

extern "C" int fn_02ead640() { return 1; }

extern "C" int data_10469908;

extern "C" int fn_02ead648() { return data_10469908; }

extern "C" int fn_02ead654() { return 255; }

extern "C" int fn_02ead65c() { return 0; }

extern "C" {
extern float data_1052bd64;
}

extern "C" float fn_02ead664(void) { return data_1052bd64; }

extern "C" unsigned char data_1052bc4c[];

extern "C" void* fn_02ead670() { return data_1052bc4c; }

extern "C" void fn_02ead67c(int a0, int a1, int a2) {}

extern "C" int fn_02ead680() { return 0; }

extern "C" int fn_02ead688() { return 0; }

extern "C" int fn_02ead690() { return 0; }

extern "C" int fn_02ead698() { return 0; }

extern "C" int fn_02ead6a0() { return 0; }

extern "C" int fn_02ead6a8() { return 1; }

extern "C" int fn_02ead6b0() { return 0; }

extern "C" const float data_10219f54;

extern "C" float fn_02ead6b8(void* p) { return data_10219f54; }

extern "C" int fn_02ead6c4() { return 0; }

extern "C" int fn_02eb2804(void*, int value) {
    if (value == 0)
        return 0;
    if (!(value != 1 && value != 2))
        return 1;
    if (value == 3)
        return 2;
    if (static_cast<unsigned>(value) - 4 <= 2)
        return 3;
    if (value == 7)
        return 4;
    if (value == 8)
        return 5;
    if (value == 9)
        return 6;
    return -1;
}

extern "C" void fn_02eb5bbc(void*, int, void*);

extern "C" void fn_030bb668(void* state);

extern "C" void fn_030bb69c(void* state);

namespace {
struct ActiveEntry {
    char padding_0[8];
    int state;
};
struct Manager {
    char padding_0[16];
    char lock[60];
    char padding_4C[0x37E98 - 0x4C];
    ActiveEntry* active;
};
} // namespace

extern "C" void fn_02eb5d38(void* object) {
    Manager* manager = (Manager*)object;
    ActiveEntry* active;
    void* lock;

    active = manager->active;
    if ((active != 0) && ((int)active->state < 7)) {
        lock = manager->lock;
        fn_030bb668(lock);
        fn_02eb5bbc(manager, (int)manager->active, (char*)lock + 60);
        fn_030bb69c(lock);
    }
}

extern "C" int fn_02ec0228(int value, int index) { return index; }

extern "C" int fn_02ec0230(int value, int index) { return index; }

extern "C" int fn_02ec08d0(void*, void*, void*);

extern "C" int fn_02ec09e8(void*, void*, void*);

extern "C" void fn_02ec0a88(void* object, void* first, void* second) {
    int result = fn_02ec08d0(object, first, second);
    if (result == 0) {
        fn_02ec09e8(object, first, second);
    }
}

extern "C" void fn_02ec0ae4(void* object, void* first, void* second) {
    int result = fn_02ec09e8(object, first, second);
    if (result == 0) {
        fn_02ec08d0(object, first, second);
    }
}

extern "C" void fn_02ec2070(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02ec2084(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02ec2098(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02ec216c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02ec2240(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_02ec2268(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02ec233c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02ec2410(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02ec27a4(int a0, int a1) {}
