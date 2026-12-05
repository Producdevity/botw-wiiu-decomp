#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"
#include "botw/bounded_record_lookup.h"

extern "C" const unsigned char data_102331d8[];

extern "C" const unsigned char data_102331e8[];

extern "C" const unsigned char data_10233200[];

extern "C" void fn_03008534(void* object, unsigned flags);

extern "C" void fn_02f7cae4(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table_1 = data_102331d8;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 16) =
            dispatch_table_1;
        const unsigned char* const dispatch_table_2 = data_102331e8;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 168) =
            dispatch_table_2;
        const unsigned char* const dispatch_table_3 = data_10233200;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 164) =
            dispatch_table_3;
        fn_03008534(object, 0);
        void* const memory = (flags & 1) ? object : 0;
        if (memory)
            fn_0308e6d0(memory);
    }
}

typedef int s32;

typedef float f32;

extern "C" void fn_02f7cce8(void*, int, int, int);

extern "C" f32 data_10232c90;

namespace {
struct Target {
    unsigned char padding_0[0x14];
    void* const* vtable;
};

struct Owner {
    unsigned char padding_0[0x1B6C];
    Target* target;
    void* const* vtable;
};
} // namespace

extern "C" void fn_02f7cec8(void* owner, s32 first, s32 second) {
    Target* target;
    void* const* vtable;

    target = ((Owner*)owner)->target;
    vtable = target->vtable;
    ((s32 (*)(void*, f32))vtable[47])(target, data_10232c90);
    fn_02f7cce8(owner, 2, -1, 0);
    fn_02f7cce8(owner, 1, first, 1);
    fn_02f7cce8(owner, 0, second, 1);
}

extern "C" f32 data_10232c94;

extern "C" void fn_02f7cf60(void* owner, s32 first, s32 second, s32 third) {
    Target* target;
    void* const* vtable;

    target = ((Owner*)owner)->target;
    vtable = target->vtable;
    ((s32 (*)(void*, f32))vtable[47])(target, data_10232c94);
    fn_02f7cce8(owner, 2, first, 1);
    fn_02f7cce8(owner, 1, second, 1);
    fn_02f7cce8(owner, 0, third, 1);
}

extern "C" int data_1046a580;

extern "C" int fn_02f7d34c() {
    int value = data_1046a580;
    data_1046a580 = 6;
    return value;
}

struct Holder {
    int value;
    void* const* vtable;
};

typedef void (*Action)(Holder*);

extern "C" Holder data_1053f3dc;

extern "C" int fn_02f7d360() {
    ((Action)data_1053f3dc.vtable[7])(&data_1053f3dc);
    return data_1053f3dc.value;
}

extern "C" void fn_02f7e0fc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02f7e110(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02f7e1a0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02f7e274(BufferedSafeString* self, const SafeString* other) {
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

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10491e58, data_10491e54, data_10232b64, Pointer,
                            data_10486708, data_10486fec, data_10232b54, Pointer, data_10486700,
                            data_10486f80, data_10232b44, Token, data_104866fc, data_10486f7c,
                            data_10232b34, Token, data_104866f8, data_10486f78, data_10232a8c);

extern "C" bool fn_02f7e388(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" bool fn_02f7e4c8(void* p) { return true; }

extern "C" bool fn_02f7e4d0(void* p) { return true; }

extern "C" unsigned int fn_02f7e580(const void* owner) {
    const unsigned char* bytes = static_cast<const unsigned char*>(owner);
    return *reinterpret_cast<const unsigned int*>(bytes + 12);
}

extern "C" const unsigned char* fn_02f7e588(const void* owner, unsigned int index) {
    const bounded_record_lookup::RecordTables* tables =
        static_cast<const bounded_record_lookup::RecordTables*>(owner);
    typedef bounded_record_lookup::KeyRecord KeyRecord;
    const bounded_record_lookup::RecordArray<KeyRecord>& array = tables->keys;
    unsigned int offset = array.count;
    unsigned long records = reinterpret_cast<unsigned long>(array.records);
    if (index < offset) {
        offset = index * sizeof(KeyRecord);
        records += offset;
    }
    return reinterpret_cast<const KeyRecord*>(records)->key;
}

extern "C" const void* fn_02f7e5d8(const void* owner, unsigned int index) {
    const bounded_record_lookup::RecordTables* tables =
        static_cast<const bounded_record_lookup::RecordTables*>(owner);
    typedef bounded_record_lookup::ValueRecord ValueRecord;
    const bounded_record_lookup::RecordArray<ValueRecord>& array = tables->values;
    unsigned int offset = array.count;
    unsigned long records = reinterpret_cast<unsigned long>(array.records);
    if (index < offset) {
        offset = index * sizeof(ValueRecord);
        records += offset;
    }
    return reinterpret_cast<const ValueRecord*>(records)->value;
}

extern "C" const float data_10232cb4;

extern "C" float fn_02f7e5f8(void* p) { return data_10232cb4; }
