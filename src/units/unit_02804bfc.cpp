#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0280c3cc(void* object, unsigned flags);

extern "C" void fn_0280195c(void* object, unsigned flags) {
    teardown::destroy<fn_0280c3cc, 0, 0>(object, flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02804eb0(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

extern "C" void fn_02804edc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02804ef0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02804fc4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02805098(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_02805118(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0280528c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02805298(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028052a4(void* p) { return false; }

extern "C" bool fn_028052ac(void* p) { return false; }

extern "C" bool fn_028052b4(void* p) { return true; }

extern "C" bool fn_028052bc(void* p) { return false; }

extern "C" bool fn_028052c4(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02805428(const void* object) {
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
    unsigned char storage[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_02805430(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02805450(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02805458(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048d108, data_1048d104, data_1013a8bc, Pointer,
                            data_1048d0e0, data_1048d0e4, data_1013a89c, Pointer, data_1048d0d8,
                            data_1048d0dc, data_1013a88c, Token, data_10485ed8, data_10486e88,
                            data_1013a87c, Token, data_10485ed0, data_10486d38, data_1013a86c);

extern "C" bool fn_02805464(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" const float data_1013aa2c;

extern "C" float fn_028055a4(void* p) { return data_1013aa2c; }

extern "C" const float data_1013ab7c;

extern "C" float fn_028055b0(void* p) { return data_1013ab7c; }

extern "C" float fn_028055bc(void* p) { return data_1013aa2c; }

extern "C" float fn_028055c8(void* p) { return data_1013aa2c; }

extern "C" float fn_028055d4(void* p) { return data_1013aa2c; }
