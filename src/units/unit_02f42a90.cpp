#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"
#include "botw/bounded_record_lookup.h"

extern "C" bool fn_02f3ce44(void* p) { return true; }

extern "C" void fn_02f351b4(void*);

extern "C" void* fn_0308e578(unsigned);

namespace {
struct ZeroInitTarget {
    unsigned char unknown_0[0x2BC];
    int value_2bc;
    int value_2c0;
    char value_2c4;
    char value_2c5;
};
} // namespace

extern "C" void* fn_02f3cfcc(void* self) {
    if (self != 0 || (self = fn_0308e578(0x2C8U)) != 0) {
        fn_02f351b4(self);
        int zero = 0;
        static_cast<ZeroInitTarget*>(self)->value_2bc = zero;
        static_cast<ZeroInitTarget*>(self)->value_2c0 = zero;
        static_cast<ZeroInitTarget*>(self)->value_2c4 = zero;
        static_cast<ZeroInitTarget*>(self)->value_2c5 = zero;
    }
    return self;
}

extern "C" void fn_02f3556c(void* object, unsigned flags);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_02f3d10c(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        fn_02f3556c(object, 2);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void fn_02f3d10c(void* object, unsigned flags);

extern "C" void fn_02e73dd8(void* object, unsigned flags);

extern "C" void fn_02f3d5f8(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        fn_02f3d10c(static_cast<unsigned char*>(object) + 48, 2);
        fn_02e73dd8(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" int fn_02e90380(void*, int);

extern "C" void* data_104698d0;

extern "C" int data_10469d58;

extern "C" unsigned char fn_02f3e034(void) {
    int result = 1;
    if (data_10469d58 != 1 && fn_02e90380(data_104698d0, 2) == 0) {
        result = 0;
    }
    return result;
}

extern "C" void fn_02f3e7e8(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        fn_02f3d10c(static_cast<unsigned char*>(object) + 48, 2);
        fn_02e73dd8(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

typedef int s32;

typedef unsigned int u32;

struct Block;

extern "C" unsigned char* fn_02e73e54(void*);

extern "C" void fn_02f3e9b4(void*);

extern "C" void fn_02f3ea24(void*, int);

extern "C" s32 data_10469d50;

extern "C" void fn_02f3eb24(struct Block* block) {
    fn_02f3e9b4(block);
    u32 index = (u32)(fn_02e73e54(block) - data_10469d50);
    if (index < 0x30U) {
        fn_02f3ea24(block, (s32)index);
    }
}

extern "C" void fn_02f4350c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02f4376c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02f43780(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02f43854(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02f43a98(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02f43aac(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02f43c30(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02f43c58(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_02f43c6c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02f43d40(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02f43efc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_02f44100(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104917fc, data_10491800, data_1022bc18, Pointer,
                            data_10486708, data_10486fec, data_1022bbf8, Pointer, data_10486700,
                            data_10486f80, data_1022bbe8, Token, data_104866fc, data_10486f7c,
                            data_1022bbd8, Token, data_104866f8, data_10486f78, data_1022ba30);

extern "C" bool fn_02f4430c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" bool fn_02f445b8(void* p) { return true; }

extern "C" unsigned char data_1022bcc8[];

extern "C" void* fn_02f445f8() { return data_1022bcc8; }

extern "C" BufferedSafeString* fn_02f44604(BufferedSafeString* self, const SafeString* other) {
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

extern "C" unsigned int fn_02f44784(const void* owner) {
    const unsigned char* bytes = static_cast<const unsigned char*>(owner);
    return *reinterpret_cast<const unsigned int*>(bytes + 12);
}

extern "C" const unsigned char* fn_02f4478c(const void* owner, unsigned int index) {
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

extern "C" const void* fn_02f447dc(const void* owner, unsigned int index) {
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

extern "C" const float data_1022bea4;

extern "C" float fn_02f447fc(void* p) { return data_1022bea4; }
