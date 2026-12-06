#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_03595118(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0359512c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03595200(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_035952d4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03595458(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0359552c(void* object, unsigned flags) {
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

extern "C" void* fn_03595540(void* storage) {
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

extern "C" void fn_035955f4(void* p, float v) { *(float*)((char*)p + 0) = v; }

extern "C" void fn_035955fc(void* p, float v) { *(float*)((char*)p + 4) = v; }

extern "C" void fn_03595604(float* values, float value) { values[2] = value; }

extern "C" void fn_0359560c(void* p, float v) { *(float*)((char*)p + 12) = v; }

extern "C" void fn_03595614(void* p, float v) { *(float*)((char*)p + 16) = v; }

extern "C" void fn_0359561c(void* p, float v) { *(float*)((char*)p + 20) = v; }

extern "C" void fn_03595624(void* p, float v) { *(float*)((char*)p + 24) = v; }

extern "C" void fn_0359562c(void* p, unsigned v) { *(unsigned*)((char*)p + 28) = v; }

namespace {
struct InferredObject {
    unsigned char unknown_0[100];
    unsigned int value;
};
} // namespace

extern "C" void fn_03595858(InferredObject* object) { object->value |= 0xcu; }

extern "C" bool fn_03595f1c(void* p) { return true; }

extern "C" void fn_03595f28(void* p, unsigned v) { *(unsigned*)((char*)p + 1340) = v; }

typedef int s32;

extern "C" void fn_030bb668(void*);

extern "C" void fn_030bb69c(void*);

namespace {
struct Object {
    char unknown_0[0x564];
    s32 count;
    char lock;
};
} // namespace

extern "C" void fn_035963a4(void* object) {
    Object* self;
    void* lock;

    self = (Object*)object;
    lock = &self->lock;
    fn_030bb668(lock);
    self->count = 0;
    fn_030bb69c(lock);
}

extern "C" bool fn_035964ec(void* p) { return true; }

extern "C" bool fn_0359652c(void* p) { return false; }

extern "C" const float data_102e72cc;

extern "C" float fn_03596570(void* p) { return data_102e72cc; }

extern "C" bool fn_0359657c(void* p) { return false; }

extern "C" bool fn_03596584(void* p) { return false; }

extern "C" bool fn_03596594(void* p) { return false; }

extern "C" bool fn_0359659c(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486df4, data_1049409c, data_102e729c, Token,
                            data_10485cd8, data_10485cdc, data_102e728c, Token, data_10485cd0,
                            data_10485cd4, data_102e727c);

extern "C" bool fn_03596720(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_03596884(void* p) { *((unsigned char*)p + 0) = 0; }

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030bb614(void*, unsigned);

extern "C" void fn_03596884(void*);

extern "C" void fn_03596890(void* object, s32 flags) {
    if (object != 0) {
        fn_03596884(object);
        fn_030bb614((char*)object + 0x14, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void fn_0308e7e8(struct ListLink*, struct ListLink*);

namespace {
struct Owner {
    char unknown_0[4];
    char list;
    char unknown_5[7];
    int count;
    int linkOffset;
    char lock;
};
struct Link {
    int first;
    int second;
};
} // namespace

extern "C" void fn_0359690c(void* object, int node) {
    Link* link;
    void* lock;
    if (node != 0) {
        link = (Link*)(node + ((Owner*)object)->linkOffset);
        if ((link->second == 0) && (link->first == 0)) {
            lock = &((Owner*)object)->lock;
            fn_030bb668(lock);
            fn_0308e7e8((ListLink*)&((Owner*)object)->list,
                        (ListLink*)(node + ((Owner*)object)->linkOffset));
            ((Owner*)object)->count += 1;
            fn_030bb69c(lock);
        }
    }
}
