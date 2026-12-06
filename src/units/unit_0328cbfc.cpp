#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_03288908(void* p) { return false; }

extern "C" const float data_102a1278;

extern "C" float fn_0328894c(void* p) { return data_102a1278; }

extern "C" bool fn_03288958(void* p) { return false; }

extern "C" bool fn_03288960(void* p) { return false; }

extern "C" bool fn_03288970(void* p) { return false; }

extern "C" bool fn_03288978(void* p) { return false; }

extern "C" void fn_0378da14(void* handle);

extern "C" int fn_0378dce8(int, void*, void*);

extern "C" void fn_03986e68(void* object, int value);

extern "C" void* data_1046cd00;

struct Opaque_0328a9d0_SourceVtable {
    unsigned char unknown_00[0x244];
    int (*value)(void* self);
};

struct Opaque_0328a9d0_Source {
    Opaque_0328a9d0_SourceVtable* vtable;
};

struct Opaque_0328a9d0_Global {
    unsigned char unknown_00[0x90];
    Opaque_0328a9d0_Source* source;
};

struct Opaque_0328a9d0 {
    unsigned char unknown_00[0x330];
    void* target;
    unsigned char unknown_334[0x208];
    unsigned char handle[4];
};

extern "C" void fn_0328a9d0(Opaque_0328a9d0* self, void* request) {
    if (request) {
        fn_0378dce8((int)self->handle, request, 0);
    } else {
        fn_0378da14(self->handle);
    }
    Opaque_0328a9d0_Source* source = ((Opaque_0328a9d0_Global*)data_1046cd00)->source;
    if (source) {
        Opaque_0328a9d0_SourceVtable* vtable = source->vtable;
        fn_03986e68(self->target, vtable->value(source));
    }
}

typedef int s32;

extern "C" int fn_03289108(void*);

extern "C" int fn_032893bc(void*);

extern "C" void fn_0339f71c(void*, void*);

namespace {
struct Target {
    unsigned char unknown_0[0x90];
    s32 flags;
};

struct Owner {
    unsigned char unknown_0[0x398];
    Target* target;
};
} // namespace

extern "C" void fn_0328b7b0(void* owner) {
    Target* target;

    fn_0339f71c(owner, (void*)(fn_03289108(owner)));
    if (fn_032893bc(owner) != 0) {
        target = ((Owner*)owner)->target;
        if (target != 0) {
            target->flags = target->flags | 4;
        }
    }
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0328d248(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0328d31c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486328, data_1048632c, data_102a1818, Token,
                            data_10485cd8, data_10485cdc, data_102a1808, Token, data_10485cd0,
                            data_10485cd4, data_102a1790);

extern "C" bool fn_0328d490(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
