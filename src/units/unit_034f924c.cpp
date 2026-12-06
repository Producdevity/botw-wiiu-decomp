#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/runtime_tag_query.h"
#include "botw/runtime_type_chain.h"

extern "C" int fn_034f4134(void* p) { return 36; }

extern "C" int fn_034f413c(void* p) { return 4; }

extern "C" void fn_034f42b8(void* p, unsigned v) { *(unsigned*)((char*)p + 40) = v; }

namespace {
struct InferredObject {
    unsigned char value;
};
} // namespace

extern "C" unsigned int fn_034f546c(const InferredObject* object) {
    return ((static_cast<unsigned int>(object->value) >> 2) & 0x1u);
}

extern "C" void fn_034f543c(void*, int);

extern "C" void fn_034f5478(void*);

extern "C" void fn_037d71ec(void*, int);

namespace {
struct TargetFlagsClearTarget {
    char unknown_0[1];
    unsigned char flags;
    char unknown_2[0x26];
    void* target;
};
} // namespace

extern "C" void fn_034f5890(void* object) {
    fn_037d71ec(static_cast<TargetFlagsClearTarget*>(object)->target, 0);
    fn_037d71ec(static_cast<TargetFlagsClearTarget*>(object)->target, 1);
    unsigned int flags = static_cast<TargetFlagsClearTarget*>(object)->flags;
    flags &= ~1;
    static_cast<TargetFlagsClearTarget*>(object)->flags = flags;
    fn_034f543c(object, 1);
    fn_034f5478(object);
}

extern "C" void fn_034f59a4(void* manager) {}

typedef int s32;

extern "C" void fn_034f602c(void*, void*);

extern "C" unsigned int fn_030c5d30(const char*);

namespace {
struct Vtable {
    char unknown_0[0x1C];
    s32 (*slot_1c)(void*);
};
struct Source {
    const char* name;
    Vtable* vtable;
};
} // namespace

extern "C" void fn_034f60e8(void* object, void* source) {
    Vtable* vtable = ((Source*)source)->vtable;
    vtable->slot_1c(source);
    fn_034f602c(object, (void*)fn_030c5d30(((Source*)source)->name));
}

extern "C" unsigned fn_034f69a8(void* p) { return *(unsigned*)((char*)p + 1640); }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_034f9600(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_034f96d4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_034f9858(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_034f986c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_034f98d4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_034f99a8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" unsigned data_10486274;

extern "C" RuntimeTag data_10490d7c;

extern "C" const RuntimeVTable data_102d0238;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102d0238; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_10490d7c;
    if (data_10486274 == 0) {
        data_10486274 = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_034f9a90(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10485f00, data_10491374, data_102d0338, Token,
                            data_10485ef8, data_10491370, data_102d0318, Token, data_10485ef4,
                            data_10491324, data_102d0238);

extern "C" bool fn_034f9ebc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" int fn_034f9f78(void* p) { return 20; }

extern "C" int fn_034f9f80(void* p) { return 4; }

extern "C" int fn_034fa174(void* p) { return 36; }

extern "C" int fn_034fa17c(void* p) { return 4; }
