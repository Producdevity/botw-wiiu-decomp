#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"
#include "botw/bounded_record_lookup.h"
#include "botw/buffered_safe_string.h"

extern "C" void* fn_03603974(void* p) { return (char*)p + 76; }

extern "C" void* fn_0360397c(void* p, unsigned v) {
    *(unsigned*)((char*)p + 12) = v;
    return (char*)p + 4;
}

extern "C" void fn_03603988(void*, void* q) { *(int*)((char*)q + 0) = 0; }

extern "C" unsigned fn_03603994(void* p) { return *(unsigned*)((char*)p + 8); }

typedef void (*Action)(void*, void*);

extern "C" void fn_036039c0(void* p) {
    char* self = (char*)p;
    void* target = *(void**)(self + 8);
    ((Action)(*(void* const* const*)((char*)target + 8))[11])(target, *(void**)(self + 4));
    *(int*)(self + 12) += 1;
}

extern "C" void fn_03603a0c(void* p) {
    char* self = (char*)p;
    void* target = *(void**)(self + 8);
    ((Action)(*(void* const* const*)((char*)target + 8))[13])(target, *(void**)(self + 4));
    *(int*)(self + 12) = 0;
    __schedule_barrier();
    *(int*)(self + 8) = 0;
}

extern "C" unsigned char data_102f8d20[];

extern "C" unsigned char data_102f8f48[];

extern "C" void* fn_0308e578(unsigned size);

extern "C" void fn_03a3e24c(void*);

namespace {
struct TwoTableInitTarget {
    unsigned char unknown_0[12];
    const void* first;
    const void* second;
    unsigned char unknown_14[0x8C];
    int value;
};
} // namespace

extern "C" void* fn_03603b10(void* object) {
    void* result;

    result = object;
    if ((result != 0) || (result = fn_0308e578(0xA4U), ((result == 0) == 0))) {
        fn_03a3e24c(result);
        static_cast<TwoTableInitTarget*>(result)->first = data_102f8d20;
        static_cast<TwoTableInitTarget*>(result)->second = data_102f8f48;
        static_cast<TwoTableInitTarget*>(result)->value = 0;
    }
    return result;
}

extern "C" void* data_1047e650;

extern "C" float fn_03603ed4() { return *(float*)((char*)data_1047e650 + 804); }

extern "C" void fn_03604a68(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03604a7c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned char data_102f8a04[];

extern "C" void* fn_03604b08() { return data_102f8a04; }

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_03a3e59c(void*, void*);

extern "C" void fn_03604b58(void* self, int flags) {
    unsigned char* vtable = data_102f8f48;
    if (self != 0) {
        *(unsigned char**)((char*)self + 16) = vtable;
        fn_03a3e59c(self, 0);
        if (flags & 1)
            fn_0308e6d0(self);
    }
}

extern "C" bool fn_03604bb8(void* p) { return false; }

extern "C" bool fn_03604bc0(void* p) { return false; }

extern "C" const float data_102f8cd0;

extern "C" float fn_03604c0c(void* p) { return data_102f8cd0; }

extern "C" unsigned int fn_03604cb0(const void* owner) {
    const unsigned char* bytes = static_cast<const unsigned char*>(owner);
    return *reinterpret_cast<const unsigned int*>(bytes + 12);
}

extern "C" const unsigned char* fn_03604cb8(const void* owner, unsigned int index) {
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

extern "C" const void* fn_03604d08(const void* owner, unsigned int index) {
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

extern "C" float fn_03604d28(void* p) { return data_102f8cd0; }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0360540c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_036054e0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_036055c8(void* p) { return false; }
