#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_027c96a4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" int fn_035fd888(void* manager, int id);

extern "C" void fn_035fed0c(void* manager, int id, int value);

extern "C" void* data_1047b054;

extern "C" void fn_027ca158(int* id) {
    void* manager = data_1047b054;
    if (manager != 0 && fn_035fd888(manager, *id) != 0) {
        fn_035fed0c(manager, *id, 0);
    }
}

extern "C" void fn_027ca4ec(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_027ca5d4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_027ca6a8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_027ca6ec(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_027ca860(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027ca86c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027ca878(void* p) { return false; }

extern "C" bool fn_027ca880(void* p) { return false; }

extern "C" bool fn_027ca888(void* p) { return true; }

extern "C" bool fn_027ca890(void* p) { return true; }

extern "C" bool fn_027ca898(void* p) { return false; }

extern "C" bool fn_027ca8a0(void* p) { return false; }

extern "C" bool fn_027ca8a8(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_027cad4c(const void* object) {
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

extern "C" void* fn_027cad54(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027cad74(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027cad7c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ced4, data_1048ced0, data_101322b0, Token,
                            data_10485ed8, data_10486e88, data_101322a0, Token, data_10485ed0,
                            data_10486d38, data_10132290);

extern "C" bool fn_027cad88(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
