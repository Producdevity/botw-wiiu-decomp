#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

typedef unsigned char u8;

typedef int s32;

extern "C" void* fn_027fe888(void*);

namespace {
struct State {
    char unknown_0[0x28];
    s32 value;
};
} // namespace

extern "C" u8 fn_02805864(void* object) {
    int result = 0;

    if (fn_027fe888(object) != 0 && ((State*)fn_027fe888(object))->value == 0) {
        result = 1;
    }
    return result;
}

typedef float f32;

extern "C" int fn_028058c0(void);

extern "C" const float data_1013aeec;

extern "C" f32 data_1013af0c;

extern "C" f32 fn_02805d80(void) {
    if (fn_028058c0() == 0) {
        return data_1013aeec;
    }
    return data_1013af0c;
}

extern "C" void fn_02807bf0(void) { fn_028058c0(); }

extern "C" void fn_0280a388(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0280a39c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0280a470(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0280a544(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0280a5c4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_0280a608(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0280a77c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0280a788(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0280a794(void* p) { return false; }

extern "C" bool fn_0280a79c(void* p) { return false; }

extern "C" bool fn_0280a7a4(void* p) { return true; }

extern "C" bool fn_0280a7ac(void* p) { return false; }

extern "C" bool fn_0280a7b4(void* p) { return false; }

extern "C" bool fn_0280a7bc(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0280aab0(const void* object) {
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

extern "C" void* fn_0280aab8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0280aad8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0280aae0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d1d0, data_1048d1cc, data_1013ad54, Pointer,
                            data_1048d0d8, data_1048d0dc, data_1013ad44, Pointer, data_10485ed8,
                            data_10486e88, data_1013ad34, Pointer, data_10485ed0, data_10486d38,
                            data_1013ad24);

extern "C" bool fn_0280aaec(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" float fn_0280abe8(void* p) { return data_1013aeec; }

extern "C" float fn_0280abf4(void* p) { return data_1013aeec; }

extern "C" float fn_0280ac00(void* p) { return data_1013aeec; }

extern "C" float fn_0280ac0c(void* p) { return data_1013aeec; }

extern "C" float fn_0280ac18(void* p) { return data_1013aeec; }
