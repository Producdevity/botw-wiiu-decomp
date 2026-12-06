#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"

extern "C" int fn_03206188(void* p) { return 204; }

extern "C" int fn_03206190(void* p) { return 4; }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0320623c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03206310(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_032089b8(void* p, unsigned v) { *(unsigned*)((char*)p + 84) = v; }

extern "C" void fn_03234a64(int, int);

extern "C" void fn_0320f994(int value, int index) { fn_03234a64(index, value + 4); }

extern "C" void fn_0320f9a4(int value, int index) { fn_03234a64(index, value + 4); }

extern "C" void fn_03234b08(int, int);

extern "C" void fn_0320f9b4(int value, int index) { fn_03234b08(index, value + 16); }

extern "C" void fn_03234bac(int, int);

extern "C" void fn_0320f9c4(int value, int index) { fn_03234bac(index, value + 28); }

extern "C" void fn_03234f3c(int, int);

extern "C" void fn_0320fa04(int value, int index) { fn_03234f3c(index, value + 88); }

extern "C" void fn_03208cd4(int value, int result);

extern "C" void fn_0322de10(int value, int index) { fn_03208cd4(value + 4, index); }

extern "C" void fn_0322de18(int value, int index) { fn_03208cd4(value + 16, index); }

extern "C" void fn_0322de20(int value, int index) { fn_03208cd4(value + 28, index); }

extern "C" void fn_0322de28(int value, int index) { fn_03208cd4(value + 40, index); }

extern "C" void fn_0322de30(int value, int index) { fn_03208cd4(value + 52, index); }

extern "C" void fn_0322de38(int value, int index) { fn_03208cd4(value + 64, index); }

extern "C" void fn_0322de40(int value, int index) { fn_03208cd4(value + 76, index); }

extern "C" void fn_0322de48(int value, int index) { fn_03208cd4(value + 88, index); }

extern "C" void fn_03208de4(int value, int result);

extern "C" void fn_0322de50(int value, int index) { fn_03208de4(value + 112, index); }

extern "C" void fn_0322de58(int value, int index) { fn_03208de4(value + 124, index); }

extern "C" void fn_0322de60(int value, int index) { fn_03208de4(value + 136, index); }

extern "C" void fn_0322de68(int value, int index) { fn_03208de4(value + 160, index); }

extern "C" void fn_0322de70(int value, int index) { fn_03208de4(value + 172, index); }

extern "C" void fn_0322de78(int value, int index) { fn_03208de4(value + 184, index); }

extern "C" void fn_0322de80(int value, int index) { fn_03208de4(value + 196, index); }

extern "C" unsigned fn_0322e59c(void* p) { return *(unsigned*)((char*)p + 204); }

extern "C" void fn_0322e5a4(void* p) { *(int*)((char*)p + 204) = 0; }

extern "C" bool fn_0322e5dc(void* p) { return *(int*)((char*)p + 204) >= 50; }

extern "C" void fn_0322e5f4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0322e608(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0322e61c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_0322e630(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0322e704(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0322e7d8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_0322e7ec(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0322e8c0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0322e994(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0322e9a8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_0322ea24(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0322eaf8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0322ebcc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_0322ef38(void* storage) {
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

typedef void (*Fn)(void*);

extern "C" unsigned fn_0322efd8(void* p) {
    void* const* vt = *(void* const**)((char*)p + 0);
    ((Fn)vt[31])(p);
    return 0;
}

extern "C" unsigned fn_0322f008(void* p) {
    void* const* vt = *(void* const**)((char*)p + 0);
    ((Fn)vt[31])(p);
    return 0;
}

extern "C" unsigned fn_0322f038(void* p) {
    void* const* vt = *(void* const**)((char*)p + 0);
    ((Fn)vt[31])(p);
    return 0;
}

typedef int s32;

extern "C" int fn_0324d56c(void*);

extern "C" int fn_0324d61c(void*, void*);

namespace {
struct Object {
    char unknown_0[8];
    char member[1];
};
} // namespace

extern "C" s32 fn_0322f74c(void* object) {
    Object* self = (Object*)object;
    s32 result = 0;

    if (fn_0324d56c(self) != 0) {
        result = fn_0324d61c(self, self->member);
    }
    return result;
}

extern "C" int fn_0324d56c(void* object);

extern "C" void fn_0324d5c4(void* object, void* member, void* arg);

extern "C" void fn_0322f7a0(char* object, void* arg) {
    if (fn_0324d56c(object)) {
        char* member = object + 8;
        fn_0324d5c4(object, member, arg);
    }
}

extern "C" void* fn_0322fbfc(void* p) { return (char*)p + 8; }

extern "C" void fn_032301e8(char* object, void* arg) {
    if (fn_0324d56c(object)) {
        char* member = object + 8;
        fn_0324d5c4(object, member, arg);
    }
}

extern "C" void* fn_03230644(void* p) { return (char*)p + 8; }

extern "C" s32 fn_03230bdc(void* object) {
    Object* self = (Object*)object;
    s32 result = 0;

    if (fn_0324d56c(self) != 0) {
        result = fn_0324d61c(self, self->member);
    }
    return result;
}

extern "C" void fn_03230c30(char* object, void* arg) {
    if (fn_0324d56c(object)) {
        char* member = object + 8;
        fn_0324d5c4(object, member, arg);
    }
}

extern "C" void* fn_0323108c(void* p) { return (char*)p + 8; }

extern "C" BufferedSafeString* fn_032320e0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_032321b4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03232288(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
