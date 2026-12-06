#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_10545564[];

extern "C" void* fn_03010980() { return data_10545564; }

extern "C" unsigned char data_10250fc0[];

extern "C" void fn_02e73d2c(void*);

extern "C" void fn_02ecfd50(void*);

extern "C" void fn_0305d6b0(void*);

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct VtableMemberInitTarget {
    char unknown_0[44];
    const void* vtable;
    char first[72];
    char second[1];
};
} // namespace

extern "C" void* fn_03010a54(void* memory) {
    VtableMemberInitTarget* object = static_cast<VtableMemberInitTarget*>(memory);

    if ((object != 0) ||
        (object = static_cast<VtableMemberInitTarget*>(fn_0308e578(0x1BCU)), object != 0)) {
        fn_02e73d2c(object);
        object->vtable = data_10250fc0;
        fn_02ecfd50(object->first);
        fn_0305d6b0(object->second);
    }
    return object;
}

extern "C" void fn_02e73dd8(void* object, unsigned flags);

extern "C" void fn_02ecfdcc(void*, unsigned);

extern "C" void fn_0305d994(void* object, unsigned flags);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_03010ab8(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0305d994((char*)object + 120, 2);
        fn_02ecfdcc((char*)object + 48, 2);
        fn_02e73dd8(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" int fn_02e73e44(void*);

extern "C" int fn_03010bec(void* object) { return fn_02e73e44(object); }

struct Holder {
    int value;
    void* const* vtable;
};

typedef void (*Action)(Holder*);

extern "C" Holder data_105456c4;

extern "C" int fn_0301133c() {
    ((Action)data_105456c4.vtable[7])(&data_105456c4);
    return data_105456c4.value;
}

extern "C" void fn_03012cb8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03012cf4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03012ddc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03012eb4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03012f88(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0301305c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned int fn_03013170(const void* owner) {
    const unsigned char* bytes = static_cast<const unsigned char*>(owner);
    return *reinterpret_cast<const unsigned int*>(bytes + 12);
}

extern "C" const unsigned char* fn_03013178(const void* owner, unsigned int index) {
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

extern "C" const void* fn_030131c8(const void* owner, unsigned int index) {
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

extern "C" const float data_10250ec0;

extern "C" float fn_030131e8(void* p) { return data_10250ec0; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10491930, data_10491934, data_10250d9c, Pointer,
                            data_10486708, data_10486fec, data_10250d4c, Pointer, data_10486700,
                            data_10486f80, data_10250d3c, Token, data_104866fc, data_10486f7c,
                            data_10250d2c, Token, data_104866f8, data_10486f78, data_10250c1c);

extern "C" bool fn_030139bc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
