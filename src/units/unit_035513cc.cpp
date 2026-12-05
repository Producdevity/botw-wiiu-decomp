#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_tag_query.h"

extern "C" void fn_03550304(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_035503dc(void* p, unsigned char v) { *((unsigned char*)p + 4) = v; }

extern "C" bool fn_035503e4(void* p) { return false; }

extern "C" bool fn_035503ec(void* p) { return false; }

extern "C" bool fn_03550490(void* object) { return (*(int*)((char*)object + 120)) == 0; }

extern "C" const unsigned char data_102e0d70[];

extern "C" void fn_035486b0(void* object, unsigned flags);

extern "C" void fn_035514dc(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table = data_102e0d70;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 12) =
            dispatch_table;
        fn_035486b0(static_cast<unsigned char*>(object) + 12, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1049406c, data_10494204, data_102e0c70, Token,
                            data_10486c80, data_104912b4, data_102e0c60, Token, data_10486c7c,
                            data_104912b0, data_102e0bd8);

extern "C" bool fn_0355153c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_035515f8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0355160c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_035516e0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_035517b4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned data_10486c7c;

extern "C" RuntimeTag data_104912b0;

extern "C" const RuntimeVTable data_102e0bd8;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102e0bd8; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104912b0;
    if (data_10486c7c == 0) {
        data_10486c7c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_035517f4(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }
