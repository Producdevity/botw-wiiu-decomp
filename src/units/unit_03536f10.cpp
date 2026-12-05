#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_tag_query.h"

extern "C" void fn_03535d1c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03535df4(void* p, unsigned char v) { *((unsigned char*)p + 4) = v; }

extern "C" bool fn_03535dfc(void* p) { return false; }

extern "C" bool fn_03535e04(void* p) { return false; }

extern "C" bool fn_03535ea8(void* object) { return (*(int*)((char*)object + 120)) == 0; }

extern "C" bool fn_03535eb8(void* p) { return *(int*)((char*)p + 312) == 2; }

extern "C" const unsigned char data_102da564[];

extern "C" void fn_035486b0(void* object, unsigned flags);

extern "C" void fn_0353704c(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table = data_102da564;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 12) =
            dispatch_table;
        fn_035486b0(static_cast<unsigned char*>(object) + 12, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486c84, data_104941e4, data_102da464, Token,
                            data_10486c80, data_104912b4, data_102da454, Token, data_10486c7c,
                            data_104912b0, data_102da3cc);

extern "C" bool fn_035370ac(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_03537168(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0353717c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03537250(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03537324(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned data_10486c7c;

extern "C" RuntimeTag data_104912b0;

extern "C" const RuntimeVTable data_102da3cc;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102da3cc; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104912b0;
    if (data_10486c7c == 0) {
        data_10486c7c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_03537364(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }
