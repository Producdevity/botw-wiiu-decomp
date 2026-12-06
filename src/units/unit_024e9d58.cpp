#include "botw/teardown.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_024e9280(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_024e92d4(void* p) { return true; }

extern "C" bool fn_024e9dac(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_024e9f20(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024e9f2c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024e9f38(void* p) { return false; }

extern "C" bool fn_024e9f40(void* p) { return false; }

extern "C" bool fn_024e9f48(void* p) { return true; }

extern "C" bool fn_024e9f50(void* p) { return false; }

extern "C" bool fn_024e9f58(void* p) { return false; }

extern "C" bool fn_024e9f60(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_024ea0c4(const void* object) {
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

extern "C" void* fn_024ea0cc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_024ea0ec(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024ea0f4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_024ea100(void* p) { return true; }

typedef bool (*Query)(void*);

extern "C" bool fn_024ea108(void* p) {
    void* const* vtable = *(void* const* const*)((char*)p + 12);
    return !((Query)vtable[83])(p);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b3f0, data_1048b3f4, data_100cd260, Pointer,
                            data_1048b288, data_1048b284, data_100cd250, Pointer, data_10485ed8,
                            data_10486e88, data_100cd240, Pointer, data_10485ed0, data_10486d38,
                            data_100cd230);

extern "C" bool fn_024ea140(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
