#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_027234dc(void*, void*);

struct Owner;

extern "C" bool fn_029534d8(void*, int, int, int, int);

namespace {
struct Object {
    Owner* owner;
    char unknown_4[0x4C];
    void* value;
};
} // namespace

extern "C" void fn_027246b8(void* object) {
    if (fn_029534d8(((Object*)object)->owner, 0x2C, 0, 0, 0) != 0) {
        fn_027234dc(object, ((Object*)object)->value);
    }
}

extern "C" void fn_027250a8(void* p, float* out) {
    const char* q = *(const char* const*)((const char*)p + 80);
    out[0] = *(const float*)(q + 0);
    out[1] = *(const float*)(q + 4);
    out[2] = *(const float*)(q + 8);
}

extern "C" bool fn_027250c8(char* self) {
    return *(unsigned*)(self + 84) >= **(unsigned**)(self + 32);
}

extern "C" void fn_02725688(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0272569c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_027256b0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02725784(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_0272586c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_027258b0(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02725a24(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02725a30(void* p) { return false; }

extern "C" bool fn_02725a38(void* p) { return false; }

extern "C" bool fn_02725a40(void* p) { return true; }

extern "C" bool fn_02725a48(void* p) { return false; }

extern "C" bool fn_02725a50(void* p) { return false; }

extern "C" bool fn_02725a58(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02725d4c(const void* object) {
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

extern "C" void* fn_02725d54(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02725d74(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02725d7c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c0d0, data_1048c0cc, data_1011dcf8, Token,
                            data_10485ed8, data_10486e88, data_1011dc80, Token, data_10485ed0,
                            data_10486d38, data_1011dc70);

extern "C" bool fn_02725d88(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
