#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void* fn_032a12a0(void* table, unsigned int key);

extern "C" void fn_03196510(void*);

extern "C" void fn_03485f68(void*);

struct Opaque_fn_03630374 {
    int count;
    unsigned char table[116];
    void* handle;
};

extern "C" void fn_03630374(Opaque_fn_03630374* object) {
    fn_03196510(fn_032a12a0(object->table, 0));
    fn_03485f68(object->handle);
    object->count = object->count + 1;
}

extern "C" unsigned char data_102fe6a4[];

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030bb614(void* object, unsigned flags);

extern "C" void fn_03631a4c(void*);

extern "C" void fn_03630750(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        (*(const void**)((char*)object + 112)) = data_102fe6a4;
        fn_03631a4c(object);
        fn_030bb614(object, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void fn_03630e94(int);

extern "C" void fn_03630f38(int value) { fn_03630e94(value); }

extern "C" void fn_03631634(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03631648(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0363165c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03631730(BufferedSafeString* self, const SafeString* other) {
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

extern "C" unsigned char data_10549fec[];

extern "C" void* fn_03631818() { return data_10549fec; }

extern "C" void* fn_03631824() { return data_10549fec; }

extern "C" unsigned char data_105589ac[];

extern "C" void* fn_036318e4() { return data_105589ac; }

extern "C" const float data_102fe598;

extern "C" float fn_036318f0(void* p) { return data_102fe598; }

extern "C" float fn_036318fc(void* p) { return data_102fe598; }

extern "C" bool fn_03631908(void* p) { return true; }

extern "C" void* fn_03631910(void* p) { return (char*)p + 4; }

extern "C" bool fn_03631918(void* p) { return false; }

extern "C" bool fn_03631920(void* p) { return false; }

extern "C" void* fn_03631928() { return data_10549fec; }

extern "C" bool fn_03631934(void* p) { return false; }

extern "C" void* fn_0363193c() { return data_10549fec; }

extern "C" bool fn_03631948(void* p) { return false; }

extern "C" const float data_102fdedc;

extern "C" float fn_03631950(void* p) { return data_102fdedc; }

extern "C" bool fn_0363195c(void* p) { return true; }

extern "C" bool fn_03631964(void* p) { return false; }

extern "C" float fn_0363196c(void* p) { return data_102fe598; }

extern "C" bool fn_03631978(void* p) { return true; }

extern "C" bool fn_03631980(void* p) { return false; }

extern "C" float fn_03631988(void* p) { return data_102fe598; }

extern "C" bool fn_03631994(void* p) { return false; }

extern "C" bool fn_0363199c(void* p) { return false; }

extern "C" bool fn_036319a4(void* p) { return false; }

extern "C" bool fn_036319ac(void* p) { return false; }

extern "C" bool fn_036319b4(void* p) { return false; }

extern "C" bool fn_036319bc(void* p) { return false; }

extern "C" bool fn_036319c4(void* p) { return false; }

extern "C" bool fn_036319cc(void* p) { return false; }
