#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_tag_query.h"

extern "C" void fn_03520aac(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03520b84(void* p, unsigned char v) { *((unsigned char*)p + 4) = v; }

extern "C" bool fn_03520b8c(void* p) { return false; }

extern "C" bool fn_03520b94(void* p) { return false; }

extern "C" bool fn_03520c38(void* object) { return (*(int*)((char*)object + 120)) == 0; }

extern "C" void fn_035213bc(void* object) {
    *(int*)((char*)object + 324) = (*(unsigned char*)((char*)object + 4)) ^ 1;
}

extern "C" const unsigned char data_102d6e84[];

extern "C" void fn_035486b0(void* object, unsigned flags);

extern "C" void fn_035214f4(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table = data_102d6e84;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 12) =
            dispatch_table;
        fn_035486b0(static_cast<unsigned char*>(object) + 12, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10494198, data_104941ec, data_102d6d4c, Token,
                            data_10486c80, data_104912b4, data_102d6d3c, Token, data_10486c7c,
                            data_104912b0, data_102d6cb4);

extern "C" bool fn_03521554(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_03521800(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03521814(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_035218e8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_035219d0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned data_10486c7c;

extern "C" RuntimeTag data_104912b0;

extern "C" const RuntimeVTable data_102d6cb4;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102d6cb4; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104912b0;
    if (data_10486c7c == 0) {
        data_10486c7c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_03521a10(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }
