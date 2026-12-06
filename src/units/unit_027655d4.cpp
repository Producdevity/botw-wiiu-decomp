#include "botw/teardown.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02764cec(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_027657fc(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02765864(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02765870(void*) { return false; }

extern "C" bool fn_02765878(void*) { return false; }

extern "C" bool fn_02765880(void* p) { return true; }

extern "C" bool fn_02765888(void* p) { return false; }

extern "C" bool fn_02765890(void* p) { return false; }

extern "C" bool fn_02765898(void*) { return true; }

extern "C" void fn_027658a0(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_027659fc(const void* object) {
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

extern "C" void* fn_02765a04(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02765a24(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02765a2c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048cc64, data_1048cc60, data_10127cb8, Pointer,
                            data_1048b5e0, data_1048b5e4, data_10127c98, Pointer, data_10485ed8,
                            data_10486e88, data_10127c88, Pointer, data_10485ed0, data_10486d38,
                            data_10127c78);

extern "C" bool fn_02765aa4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
