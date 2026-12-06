#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/buffered_safe_string.h"
#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_03013c68(void* p) { return true; }

extern "C" const unsigned char data_10251fd4[];

extern "C" const unsigned char data_10251fe4[];

extern "C" const unsigned char data_10251ffc[];

extern "C" void fn_03008534(void* object, unsigned flags);

extern "C" void fn_03013c98(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table_1 = data_10251fd4;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 16) =
            dispatch_table_1;
        const unsigned char* const dispatch_table_2 = data_10251fe4;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 168) =
            dispatch_table_2;
        const unsigned char* const dispatch_table_3 = data_10251ffc;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 164) =
            dispatch_table_3;
        fn_03008534(object, 0);
        void* const memory = (flags & 1) ? object : 0;
        if (memory)
            fn_0308e6d0(memory);
    }
}

typedef int s32;

extern "C" void* fn_0308e578(unsigned);

extern "C" void fn_02e7ace8(void*);

extern "C" s32 data_10251a8c;

namespace {
struct VtableAssignTarget {
    unsigned char unknown_0[0x10];
    s32* vtable;
};
} // namespace

extern "C" void* fn_03013d94(void* object) {
    void* result;

    result = object;
    if ((result != 0) || (result = fn_0308e578(0x330U), ((result == 0) == 0))) {
        fn_02e7ace8(result);
        static_cast<VtableAssignTarget*>(result)->vtable = &data_10251a8c;
    }
    return result;
}

extern "C" void fn_0305d994(void* object, unsigned flags);

extern "C" void fn_02e73dd8(void* object, unsigned flags);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_03013de8(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        fn_0305d994(static_cast<unsigned char*>(object) + 76, 2);
        fn_02e73dd8(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_0305d818(void* p, unsigned mask);

extern "C" bool fn_03014478(void* object, int value) { return fn_0305d818((char*)object + 76, 0); }

extern "C" void fn_02ec716c(void*, void*);

extern "C" void fn_03014484(void*);

extern "C" char* data_10469a30;

extern "C" void fn_030147b8(void* self) {
    unsigned char found = 0;
    fn_02ec716c(data_10469a30, &found);
    char flag = found;
    if (flag != 0) {
        fn_03014484(self);
    }
}

struct Holder {
    int value;
    void* const* vtable;
};

typedef void (*Action)(Holder*);

extern "C" Holder data_10545840;

extern "C" int fn_03014d3c() {
    ((Action)data_10545840.vtable[7])(&data_10545840);
    return data_10545840.value;
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03015940(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03015a14(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03015b14(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03015be8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned int fn_03015d00(const void* owner) {
    const unsigned char* bytes = static_cast<const unsigned char*>(owner);
    return *reinterpret_cast<const unsigned int*>(bytes + 12);
}

extern "C" const unsigned char* fn_03015d08(const void* owner, unsigned int index) {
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

extern "C" const void* fn_03015d58(const void* owner, unsigned int index) {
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

extern "C" const float data_10251848;

extern "C" float fn_03015d78(void* p) { return data_10251848; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10491938, data_1049193c, data_10251704, Pointer,
                            data_10486708, data_10486fec, data_102516e4, Pointer, data_10486700,
                            data_10486f80, data_102516d4, Token, data_104866fc, data_10486f7c,
                            data_102516c4, Token, data_104866f8, data_10486f78, data_102515b4);

extern "C" bool fn_030165dc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
