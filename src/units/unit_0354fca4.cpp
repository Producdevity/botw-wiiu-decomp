#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"
#include "botw/runtime_tag_query.h"

extern "C" void fn_0354f178(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0354f1a4(void* p) { return (char*)p + 4; }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0354f1ac(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0354f280(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0354f354(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0354f368(void* p) { return false; }

extern "C" bool fn_0354f374(void* p) { return false; }

extern "C" bool fn_0354f380(void* p) { return false; }

extern "C" void fn_0354f388(void* object) {
    *(int*)object = 0;
    *(unsigned char*)((char*)object + 4) = 0;
}

extern "C" int fn_0354f398(void* p) { return -1; }

extern "C" bool fn_0354f3a0(void* p) { return false; }

extern "C" bool fn_0354f3a8(void* p) { return false; }

extern "C" void fn_03548860(void*);

extern "C" float data_102e0a7c;

namespace {
struct BaseValueResetTarget {
    char unknown_0[0xC];
    char base[0x1B4];
    int value_1c0;
    float value_1c4;
};
} // namespace

extern "C" void fn_0354fa94(void* object) {
    BaseValueResetTarget* self = static_cast<BaseValueResetTarget*>(object);
    fn_03548860(self->base);
    self->value_1c0 = 0;
    self->value_1c4 = data_102e0a7c;
}

extern "C" const unsigned char data_102e09f4[];

extern "C" void fn_035486b0(void* object, unsigned flags);

extern "C" void fn_0354fd5c(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table = data_102e09f4;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 12) =
            dispatch_table;
        fn_035486b0(static_cast<unsigned char*>(object) + 12, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104941c0, data_10494b18, data_102e088c, Token,
                            data_10486c80, data_104912b4, data_102e087c, Token, data_10486c7c,
                            data_104912b0, data_102e07f4);

extern "C" bool fn_0354fdbc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" unsigned data_10486c7c;

extern "C" RuntimeTag data_104912b0;

extern "C" const RuntimeVTable data_102e07f4;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102e07f4; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104912b0;
    if (data_10486c7c == 0) {
        data_10486c7c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_035502c8(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }
