#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_036fb3d8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_036fb4ac(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_036fb580(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_036fb594(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_036fb668(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_036fb73c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int fn_036fb81c() { return 0; }

extern "C" void fn_036fb824(void*, void*) {}

extern "C" void fn_036fb828(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" {
extern float data_1030a108;
}

extern "C" float fn_036fb83c(void) { return data_1030a108; }

extern "C" const float data_1030a10c;

extern "C" float fn_036fb848(void* p) { return data_1030a10c; }

extern "C" void fn_036fb854(void*) {}

extern "C" void fn_036fb858(void*) {}

extern "C" BufferedSafeString* fn_036fb85c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_036fb930(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_036fba04(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" char* data_1047bf14;

namespace {
struct Entry {
    char padding_0[0xC];
    unsigned bits;
};
struct Item {
    char padding_0[4];
    unsigned flags;
};
struct Manager {
    char padding_0[0x940];
    Entry* entry;
};
} // namespace

extern "C" int fn_036fc490(void* object) {
    Entry* entry;

    if (((((Item*)object)->flags & 1) ^ 1) != 0 ||
        (data_1047bf14 != 0 && (entry = ((Manager*)data_1047bf14)->entry, entry != 0) &&
         ((entry->bits >> 3) & 1))) {
        return 0;
    }
    return 1;
}

extern "C" int fn_036fc490(void*);

extern "C" void fn_03702b24(void*);

extern "C" void fn_03704d60(void*);

extern "C" void fn_03708068(void*);

extern "C" void fn_03906678(int);

extern "C" void fn_036fc4dc(char* self) {
    if (fn_036fc490(self) != 0) {
        fn_03702b24(*(void**)(self + 0x24));
        fn_03704d60(*(void**)(self + 0x28));
        fn_03708068(*(void**)(self + 0x2C));
        fn_03906678(*(int*)(self + 0x30));
    }
}

extern "C" void fn_035bfd80(int);

extern "C" void fn_036ff48c(void* object) {
    fn_035bfd80(*(int*)(*(char**)((char*)object + 16) + 8));
}

extern "C" void fn_035ad164(int);

extern "C" void fn_036ff684(void* object) { fn_035ad164(*(int*)((char*)object + 24)); }

namespace {
struct InferredObject {
    unsigned char padding_0[8];
    unsigned char value;
};
} // namespace

extern "C" void fn_03700a38(InferredObject* object) { object->value |= 0x1u; }

extern "C" void fn_03701fd0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03702154(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03702168(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03702200(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_037022d4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_037023a8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03702430(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03702504(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_037025d8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" {
extern unsigned char data_1047bf4c;
}

extern "C" unsigned char fn_037025ec(void) { return data_1047bf4c; }

extern "C" unsigned char data_1047bf4d[];

extern "C" void* fn_037025f8() { return data_1047bf4d; }

extern "C" unsigned char data_1047bf4e[];

extern "C" void* fn_03702610() { return data_1047bf4e; }
