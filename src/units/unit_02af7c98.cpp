#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02af38c4(void* p) { return (*(unsigned short*)((char*)p + 8) >> 1) & 1; }

extern "C" int fn_02af38d0(void* object) { return (*(unsigned short*)((char*)object + 8)) & 1; }

extern "C" bool fn_02af38dc(void* p) { return (*(unsigned short*)((char*)p + 8) >> 7) & 1; }

extern "C" void fn_02af38e8(void* object) { *(unsigned short*)((char*)object + 8) = 0; }

extern "C" void fn_02b0b098(void*);

extern "C" void fn_0308e6d0(void*);

namespace {
struct ResourceOwner {
    char unknown_0[0x550];
    void* resource;
};
} // namespace

extern "C" void fn_02af61c4(void* object) {
    ResourceOwner* self;
    void* resource;

    self = static_cast<ResourceOwner*>(object);
    resource = self->resource;
    if (resource != 0) {
        fn_02b0b098(resource);
        fn_0308e6d0(self->resource);
        self->resource = 0;
    }
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02af7ec0(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

extern "C" void fn_02af7eec(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02af8070(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02af8084(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02af8098(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02af816c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02af8240(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_02af8254(void* p) { return true; }

extern "C" bool fn_02af8290(void* p) { return false; }

extern "C" const float data_101a9098;

extern "C" float fn_02af829c(void* p) { return data_101a9098; }

extern "C" bool fn_02af82a8(void* p) { return false; }

extern "C" bool fn_02af82b0(void* p) { return false; }

extern "C" bool fn_02af82c0(void* p) { return false; }

extern "C" bool fn_02af82c8(void* p) { return false; }

extern "C" bool fn_02af82d4(void* p) { return (*(unsigned*)((char*)p + 868) >> 6) & 1; }

extern "C" bool fn_02af82f0(void* p) { return true; }

extern "C" bool fn_02af830c(void* p) { return false; }

extern "C" bool fn_02af8314(void* p) { return false; }

extern "C" bool fn_02af831c(void* p) { return true; }

extern "C" bool fn_02af8328(void* p) { return false; }

extern "C" void fn_02af8330(int value, void* object, void* other) {
    *(int*)object = -1;
    *(int*)other = 0;
}

extern "C" bool fn_02af8344(void* p) { return false; }

extern "C" bool fn_02af834c(void* p) { return false; }

extern "C" bool fn_02af8354(void* p) { return false; }

extern "C" bool fn_02af835c(void* p) { return true; }

extern "C" int fn_02af8364(void* p) { return 8; }

extern "C" bool fn_02af837c(void* p) { return false; }

extern "C" BufferedSafeString* fn_02af83e4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02af84b8(BufferedSafeString* self, const SafeString* other) {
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

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10485ce0, data_10485ce4, data_101a8fc0, Token,
                            data_10485cd8, data_10485cdc, data_101a8f60, Token, data_10485cd0,
                            data_10485cd4, data_101a8e70);

extern "C" bool fn_02af85a4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" int fn_02af8660() { return 0; }
