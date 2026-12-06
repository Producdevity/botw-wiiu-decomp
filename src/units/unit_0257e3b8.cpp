#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" float fn_0257a850(const float* values) { return values[85]; }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0257e724(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0257e7f8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0257e918(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0257e924(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0257e930(void* p) { return false; }

extern "C" bool fn_0257e938(void* p) { return false; }

extern "C" bool fn_0257e940(void* p) { return true; }

extern "C" bool fn_0257e948(void* p) { return false; }

extern "C" bool fn_0257e950(void* p) { return true; }

extern "C" unsigned fn_0257e968(void* p) { return *(unsigned*)((char*)p + 24); }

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

extern "C" void* fn_0257e970(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0257e990(void* p) { return false; }

extern "C" bool fn_0257e9a4(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048baa8, data_1048baac, data_100e4000, Pointer,
                            data_1048b8dc, data_1048b8d8, data_100e3eb0, Pointer, data_10485ed8,
                            data_10486e88, data_100e3ea0, Pointer, data_10485ed0, data_10486d38,
                            data_100e3e90);

extern "C" bool fn_0257e9ac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
