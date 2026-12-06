#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"
#include "botw/runtime_tag_query.h"

extern "C" void fn_0352e930(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0352ea08(void* p, unsigned char v) { *((unsigned char*)p + 4) = v; }

extern "C" bool fn_0352ea10(void* p) { return false; }

extern "C" bool fn_0352ea18(void* p) { return false; }

extern "C" bool fn_0352eabc(void* object) { return (*(int*)((char*)object + 120)) == 0; }

extern "C" unsigned char data_102d8dbc[];

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct ValuePairTableInitTarget {
    signed char flag;
    char unknown_1[3];
    const void* table;
    int first;
    char unknown_c[8];
    int second;
};
} // namespace

extern "C" void fn_0352eb5c(void* storage, int first, int second) {
    ValuePairTableInitTarget* object = static_cast<ValuePairTableInitTarget*>(storage);

    if (object != 0 ||
        (object = static_cast<ValuePairTableInitTarget*>(fn_0308e578(0x18U)), object != 0)) {
        object->first = first;
        object->second = second;
        object->table = data_102d8dbc;
        object->flag = 0;
    }
}

extern "C" bool fn_0352ee0c(void* p) { return *(int*)((char*)p + 324) == 2; }

extern "C" void fn_0352ee20(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0352ee34(void* p) { return true; }

extern "C" unsigned fn_0352ee3c(void* p) { return *(unsigned*)((char*)p + 12); }

extern "C" void fn_0352ee44(void* p, unsigned v) { *(unsigned*)((char*)p + 12) = v; }

extern "C" void fn_0352ee4c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0352ee60(void* p) { return true; }

extern "C" unsigned fn_0352ee68(void* p) { return *(unsigned*)((char*)p + 12); }

extern "C" void fn_0352ee70(void* p, unsigned v) { *(unsigned*)((char*)p + 12) = v; }

extern "C" void fn_0352ee78(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0352ee8c(void* p) { return true; }

extern "C" unsigned fn_0352ee94(void* p) { return *(unsigned*)((char*)p + 12); }

extern "C" void fn_0352ee9c(void* p, unsigned v) { *(unsigned*)((char*)p + 12) = v; }

extern "C" void fn_0352eea4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0352eeb8(void* p) { return true; }

extern "C" unsigned fn_0352eec0(void* p) { return *(unsigned*)((char*)p + 12); }

extern "C" void fn_0352eec8(void* p, unsigned v) { *(unsigned*)((char*)p + 12) = v; }

extern "C" void fn_0352eed0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned fn_0352eee4(void* p) { return *(unsigned*)((char*)p + 12); }

extern "C" void fn_0352eeec(void* p, unsigned v) { *(unsigned*)((char*)p + 12) = v; }

extern "C" void fn_0352eef4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0352ef08(void* p) { return true; }

extern "C" void fn_0352ef2c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0352ef40(void* p) { return true; }

extern "C" unsigned fn_0352ef48(void* p) { return *(unsigned*)((char*)p + 12); }

extern "C" void fn_0352ef50(void* p, unsigned v) { *(unsigned*)((char*)p + 12) = v; }

extern "C" void fn_0352ef58(void* object) {
    *(unsigned char*)(*(char**)((char*)object + 8) + 396) = 1;
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0352ef7c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0352f050(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0352f124(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03548710(int, int, int, int);

extern "C" void fn_0352f188(int value, int index, int count) {
    fn_03548710(value + 12, index, count, 0x0);
}

extern "C" const unsigned char data_102d8f34[];

extern "C" void fn_035486b0(void* object, unsigned flags);

extern "C" void fn_0352f850(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table = data_102d8f34;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 12) =
            dispatch_table;
        fn_035486b0(static_cast<unsigned char*>(object) + 12, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048f110, data_104941d8, data_102d8e34, Token,
                            data_10486c80, data_104912b4, data_102d8e24, Token, data_10486c7c,
                            data_104912b0, data_102d8e04);

extern "C" bool fn_0352f8b0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" unsigned data_10486c7c;

extern "C" RuntimeTag data_104912b0;

extern "C" const RuntimeVTable data_102d8e04;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102d8e04; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104912b0;
    if (data_10486c7c == 0) {
        data_10486c7c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_0352fa1c(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }
