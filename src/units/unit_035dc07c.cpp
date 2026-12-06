#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_035d58d4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_035d59a8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_035d5a7c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_035d5a90(void* p) { return true; }

extern "C" bool fn_035d5a9c(void* p) { return true; }

extern "C" bool fn_035d5ad8(void* p) { return true; }

extern "C" BufferedSafeString* fn_035d5b0c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_035d5be0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_035d5cb4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_035d5cc8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

typedef int s32;

extern "C" void* fn_0308e578(unsigned);

extern "C" s32 data_102ed448;

namespace {
struct ValueTableInitTarget {
    char unknown_0[0x10];
    s32 value;
    s32* table;
};
} // namespace

extern "C" void fn_035d5cdc(void* storage) {
    ValueTableInitTarget* object = static_cast<ValueTableInitTarget*>(storage);

    if (object != 0 ||
        (object = static_cast<ValueTableInitTarget*>(fn_0308e578(0x18U)), object != 0)) {
        object->value = 0;
        object->table = &data_102ed448;
    }
}

extern "C" void* fn_0308e5a0(unsigned, void*, int);

struct ByamlHeader;

struct ByamlView;

extern "C" void* fn_0396bdd8(void*, const void*);

namespace {
struct Owner {
    char unknown_0[0x10];
    ByamlView* view;
};
} // namespace

extern "C" void fn_035d5e24(void* owner, struct ByamlHeader* header, void* heap) {
    ByamlView* view = (ByamlView*)fn_0308e5a0(8U, heap, 4);

    if (view != 0) {
        view = (ByamlView*)fn_0396bdd8(view, header);
    }
    ((Owner*)owner)->view = view;
}

struct ByamlIter;

extern "C" int fn_0396ce3c(const ByamlIter* iter);

extern "C" void fn_035d6320(void* object) { fn_0396ce3c(*(const ByamlIter**)((char*)object + 16)); }

struct Format_035d6b18 {
    unsigned char unknown_0[576];
    int kind;
    unsigned int format;
};

extern "C" int fn_035d6b18(const Format_035d6b18* format) {
    if (format == 0) {
        return 0;
    }
    if (format->kind == 1) {
        return 1;
    }
    int result = 0;
    switch (format->format) {
    case 0x1800011:
    case 0x1800012:
        result = 2;
        break;
    case 0x1800006:
        result = 3;
        break;
    }
    return result;
}

struct Format_035d6b18;

extern "C" int fn_035d6b18(const Format_035d6b18* format);

extern "C" int fn_035d6b84(void* object) { return fn_035d6b18(*(const Format_035d6b18**)object); }

extern "C" unsigned char fn_035d6e5c(void* p) { return *((unsigned char*)p + 188); }

extern "C" float fn_035d6fb8(void* p) { return *(float*)((char*)p + 220); }

extern "C" unsigned char fn_035d6fc0(void* p) { return *((unsigned char*)p + 236); }

extern "C" unsigned char fn_035d76b4(void* p) { return *((unsigned char*)p + 204); }

extern "C" unsigned char fn_035d7730(void* p) { return *((unsigned char*)p + 204); }

extern "C" unsigned char fn_035d7834(void* p) { return *((unsigned char*)p + 204); }

extern "C" float fn_035d7938(void* p) { return *(float*)((char*)p + 348); }

extern "C" float fn_035d7940(void* p) { return *(float*)((char*)p + 364); }

extern "C" float fn_035d7948(void* p) { return *(float*)((char*)p + 380); }

extern "C" unsigned char fn_035d7950(void* p) { return *((unsigned char*)p + 332); }

extern "C" unsigned char fn_035d79e4(void* p) { return *((unsigned char*)p + 332); }

extern "C" unsigned char fn_035d7a78(void* p) { return *((unsigned char*)p + 332); }

extern "C" unsigned char fn_035d8484(void* p) { return *((unsigned char*)p + 204); }

extern "C" unsigned char fn_035d84e8(void* p) { return *((unsigned char*)p + 204); }

extern "C" unsigned char fn_035d8584(void* p) { return *((unsigned char*)p + 204); }

extern "C" float fn_035d8620(void* p) { return *(float*)((char*)p + 284); }

extern "C" float fn_035d8628(void* p) { return *(float*)((char*)p + 300); }

extern "C" float fn_035d8630(void* p) { return *(float*)((char*)p + 316); }

extern "C" float fn_035d8638(void* p) { return *(float*)((char*)p + 332); }

extern "C" unsigned char fn_035d8640(void* p) { return *((unsigned char*)p + 348); }

extern "C" unsigned char fn_035d86d4(void* p) { return *((unsigned char*)p + 348); }

extern "C" unsigned char fn_035d8768(void* p) { return *((unsigned char*)p + 348); }

extern "C" unsigned char fn_035d87fc(void* p) { return *((unsigned char*)p + 348); }

extern "C" void fn_035d9188(const float* input, float* output) {
    output[0] = input[63];
    output[1] = input[64];
    output[2] = input[65];
}

extern "C" void fn_035d91a4(const float* input, float* output) {
    output[0] = input[69];
    output[1] = input[70];
    output[2] = input[71];
}

extern "C" unsigned char fn_035d91c0(void* p) { return *((unsigned char*)p + 188); }

extern "C" unsigned char fn_035d9310(void* p) { return *((unsigned char*)p + 188); }

extern "C" unsigned char fn_035d9460(void* p) { return *((unsigned char*)p + 300); }

extern "C" unsigned char fn_035d9534(void* p) { return *((unsigned char*)p + 300); }

extern "C" unsigned char fn_035da40c(void* p) { return *((unsigned char*)p + 88); }

extern "C" float fn_035da578(void* p) { return *(float*)((char*)p + 216); }

extern "C" float fn_035da580(void* p) { return *(float*)((char*)p + 232); }

extern "C" float fn_035da588(void* p) { return *(float*)((char*)p + 248); }

extern "C" unsigned char fn_035da590(void* p) { return *((unsigned char*)p + 152); }

extern "C" unsigned char fn_035db7f8(void*, void*, void*, void*, void*, void* p) {
    if (p)
        return static_cast<unsigned char*>(p)[52];
    return 0;
}

extern "C" int fn_03173b80(void*);

extern "C" void* data_1046ce48;

extern "C" unsigned char fn_035db80c(void) {
    int result = 1;
    if (data_1046ce48 != 0 && fn_03173b80(data_1046ce48) != 0) {
        result = 0;
    }
    return result;
}

extern "C" int fn_03173ba4(void*);

extern "C" unsigned char fn_035dbb4c(void) {
    int result = 1;
    if (data_1046ce48 != 0 && fn_03173ba4(data_1046ce48) != 0) {
        result = 0;
    }
    return result;
}

extern "C" int fn_03173bc8(void*);

extern "C" unsigned char fn_035dbb98(void) {
    int result = 1;
    if (data_1046ce48 != 0 && fn_03173bc8(data_1046ce48) == 0) {
        result = 0;
    }
    return result;
}

extern "C" unsigned char fn_035dbbe4(void) {
    int result = 1;
    if (data_1046ce48 != 0 && fn_03173bc8(data_1046ce48) != 0) {
        result = 0;
    }
    return result;
}

extern "C" void fn_035dc184(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_035dc1c8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_035dc3f8(void* p) { return true; }

extern "C" void fn_035dc428(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_035dc43c(void* p) { return true; }

extern "C" bool fn_035dc448(void* p) { return true; }

extern "C" void fn_035dc470(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_035dc484(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_035dc49c(void* p) { return true; }

extern "C" const float data_102edb30;

extern "C" float fn_035dc4a4(void* p) { return data_102edb30; }

extern "C" bool fn_035dc4b0(void* p) { return true; }

extern "C" void fn_035dc4b8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_035dc4cc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_035dc4e0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_035dc4f4(void* p) { return true; }

extern "C" const float data_102ed45c;

extern "C" float fn_035dc4fc(void* p) { return data_102ed45c; }

extern "C" void fn_035dc508(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_035dc51c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_035dc530(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_035dc544(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_035dc558(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_035dc56c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_035dc580(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_035dc594(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_035dc5a8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_035dc5bc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_035dc5d0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_035dc5e4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_035dc5f8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_035dc60c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_035dc620(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_035dc634(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_035dc648(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
