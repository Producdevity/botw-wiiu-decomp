#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/proc_accessor.h"

extern "C" void fn_0384b6e4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0384b6f8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0384b70c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0384b720(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0384b7f4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0384b8c8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_0384b8dc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0384b9b0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" unsigned* fn_0384ba98(unsigned* context) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(4));
    if (context) {
        context[0] = 0;
    }
    return context;
}

extern "C" void fn_0384bb3c(ProcAccessor* accessor);

extern "C" void fn_0384bb94(ProcAccessor* accessor, unsigned flags) {
    if (accessor) {
        fn_0384bb3c(accessor);
        if (flags & 1)
            fn_0308e6d0(accessor);
    }
}

typedef unsigned char u8;

typedef int s32;

struct StateRecordRef;

extern "C" bool fn_0378c788(const StateRecordRef*);

extern "C" int fn_0378c7b0(void*);

extern "C" u8 fn_0384bbe4(s32 base) {
    s32 result;

    result = 1;
    if ((fn_0378c788((const StateRecordRef*)(base + 4)) == 0) &&
        (fn_0378c7b0((void*)(base + 4)) == 0)) {
        result = 0;
    }
    return result;
}

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0378c550(void*);

namespace {
struct RecordBoundsInitTarget {
    s32 first;
    char record[8];
    s32 last;
};
} // namespace

extern "C" void* fn_0384be44(void* memory) {
    RecordBoundsInitTarget* object = static_cast<RecordBoundsInitTarget*>(memory);

    if ((object != 0) ||
        (object = static_cast<RecordBoundsInitTarget*>(fn_0308e578(0x10U)), ((object == 0) == 0))) {
        object->first = 0;
        fn_0378c550(object->record);
        object->last = 0;
    }
    return object;
}

extern "C" unsigned fn_03792364(void*);

extern "C" void* fn_037b5e8c(void*, const void*, void*, void*, int, int, int);

extern "C" void* data_1047c250;

extern "C" char* data_1047c2b8;

namespace {
struct Source {
    void* data;
    void* const* vtable;
};
struct Owner {
    char unknown_0[4];
    char record[8];
    s32 value;
};
} // namespace

extern "C" void fn_0384bea0(void* owner, void* source, s32 extra, s32 value) {
    void* const* vtable;
    void* data;

    ((s32 (*)(void*))(vtable = ((Source*)source)->vtable)[7])(source);
    data = ((Source*)source)->data;
    fn_037b5e8c(data_1047c2b8, data, (void*)(fn_03792364(data_1047c250)), ((Owner*)owner)->record,
                extra, 0, 2);
    ((Owner*)owner)->value = value;
}

extern "C" unsigned data_10580cf0;

extern "C" float data_10580cf4;

extern "C" float data_10580cf8;

extern "C" unsigned data_10580cfc;

extern "C" const float data_10326608;

extern "C" const float data_1032660c;

extern "C" void fn_0384bf38() {
    data_10580cf0 = 0;
    data_10580cf4 = data_10326608;
    data_10580cf8 = data_1032660c;
    data_10580cfc = 0x8004efu;
}
