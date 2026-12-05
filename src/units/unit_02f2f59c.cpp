#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_02f2dc94(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02f2dca8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02f2dcbc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02f2dd90(BufferedSafeString* self, const SafeString* other) {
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

extern "C" int data_10228dd8;

extern "C" void fn_02f2de78(void* self) {
    void* object = self;
    if (object != 0 || (object = fn_0308e578(0xCU)) != 0) {
        *(int*)((char*)object + 0) = 0;
        *(int*)((char*)object + 4) = 0;
        *(int**)((char*)object + 8) = &data_10228dd8;
    }
}

extern "C" void fn_02f2dec4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_02f07670(void* storage, const void* arg);

extern "C" void fn_02f351b4(void*);

extern "C" unsigned char data_102292b0[];

extern "C" void* fn_02f2e094(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(1256);
        if (!storage)
            return storage;
    }
    fn_02f07670(storage, arg);
    *(const void**)((char*)storage + 16) = data_102292b0;
    *(unsigned*)((char*)storage + 164) = 0;
    *(unsigned*)((char*)storage + 168) = 0;
    *(unsigned*)((char*)storage + 172) = 0;
    *(unsigned*)((char*)storage + 176) = 0;
    *(unsigned*)((char*)storage + 180) = 0;
    *(unsigned*)((char*)storage + 184) = 0;
    *(unsigned*)((char*)storage + 188) = 0;
    *(unsigned*)((char*)storage + 192) = 0;
    *(unsigned*)((char*)storage + 196) = 0;
    *(unsigned*)((char*)storage + 200) = 0;
    *(unsigned*)((char*)storage + 204) = 0;
    {
        char* m1 = (char*)storage + 208;
        if (!m1)
            m1 = (char*)fn_0308e578(168);
        if (m1) {
            *(unsigned*)(m1) = 0;
            *(unsigned short*)(m1 + 4) = 0;
            *(unsigned short*)(m1 + 6) = 0;
        }
    }
    {
        char* m2 = (char*)storage + 376;
        if (!m2)
            m2 = (char*)fn_0308e578(168);
        if (m2) {
            *(unsigned*)(m2) = 0;
            *(unsigned short*)(m2 + 4) = 0;
            *(unsigned short*)(m2 + 6) = 0;
        }
    }
    fn_02f351b4((char*)storage + 544);
    *(unsigned char*)((char*)storage + 1244) = 0;
    *(unsigned char*)((char*)storage + 1245) = 0;
    *(unsigned*)((char*)storage + 1248) = 0;
    *(unsigned*)((char*)storage + 1252) = 0;
    return storage;
}
