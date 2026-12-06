#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0286db30(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0286db74(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0286dd80(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0286dd8c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0286dd98(void* p) { return false; }

extern "C" bool fn_0286dda0(void* p) { return false; }

extern "C" bool fn_0286dda8(void* p) { return true; }

extern "C" bool fn_0286ddb0(void* p) { return false; }

extern "C" bool fn_0286ddb8(void* p) { return false; }

extern "C" bool fn_0286ddc0(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0286e0b4(const void* object) {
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

extern "C" void* fn_0286e0bc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0286e0dc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0286e0e4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d79c, data_1048d798, data_10149f24, Pointer,
                            data_1048c358, data_1048c354, data_10149f04, Pointer, data_10485ed8,
                            data_10486e88, data_10149ef4, Pointer, data_10485ed0, data_10486d38,
                            data_10149ee4);

extern "C" bool fn_0286e0f0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
