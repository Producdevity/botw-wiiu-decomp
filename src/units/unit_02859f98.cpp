#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/lookup_scalar.h"
#include "botw/runtime_type_chain.h"

extern "C" const unsigned char data_10147864[];

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0378da14(void* handle);

extern "C" bool fn_0378da88(void* context);

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_037d6a30(void*, int);

struct Opaque_02858c50 {
    unsigned char unknown_0[12];
    const void* vtable_c;
    unsigned char unknown_10[16];
    unsigned char handle_20[4];
    unsigned char unknown_24[8];
    unsigned char handle_2c[4];
    unsigned char unknown_30[8];
    unsigned char base_38[4];
};

extern "C" void fn_02858c50(Opaque_02858c50* self, unsigned flags) {
    if (self) {
        self->vtable_c = data_10147864;
        if (fn_0378da88(self->handle_20)) {
            fn_0378da14(self->handle_20);
        }
        if (fn_0378da88(self->handle_2c)) {
            fn_0378da14(self->handle_2c);
        }
        fn_037d6a30(self->base_38, 2);
        fn_0378da14(self->handle_2c);
        fn_0378da14(self->handle_20);
        fn_037b7d90(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" bool fn_02858cfc(void* p) { return true; }

extern "C" void fn_0285a428(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0285a43c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0285a450(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0285a524(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_0285a5f8(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0285a660(void* owner, const unsigned char* input, const void* key) {
    return lookup_copy::store_scalar<4>(owner, input, key);
}

extern "C" bool fn_0285a7c0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0285a7cc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0285a7d8(void* p) { return false; }

extern "C" bool fn_0285a7e0(void* p) { return false; }

extern "C" bool fn_0285a7e8(void* p) { return true; }

extern "C" bool fn_0285a7f0(void* p) { return false; }

extern "C" bool fn_0285a7f8(void* p) { return false; }

extern "C" bool fn_0285a800(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0285aab0(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

namespace {
struct PointerArray {
    unsigned int count;
    void* const* entries;
    bool contains(unsigned int index) const {
        return static_cast<unsigned int>(index) < static_cast<unsigned int>(count);
    }
};

struct ObjectFields {
    unsigned char unknown_0[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_0285aab8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0285aad8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0285aae0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d704, data_1048d700, data_1014776c, Token,
                            data_10485ed8, data_10486e88, data_101476f4, Token, data_10485ed0,
                            data_10486d38, data_101476e4);

extern "C" bool fn_0285aaec(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
