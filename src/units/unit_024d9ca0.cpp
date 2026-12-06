#include "botw/teardown.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_024d85c0(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_024d8f1c(char* self) {
    float radius = **(float**)(self + 52);
    float squared = radius * radius;
    return *(float*)(self + 104) > squared;
}

extern "C" bool fn_024d8ff0(char* self) {
    float radius = **(float**)(self + 40);
    float squared = radius * radius;
    return *(float*)(self + 104) > squared;
}

extern "C" bool fn_024d9448(char* self) {
    float radius = **(float**)(self + 48);
    float squared = radius * radius;
    return *(float*)(self + 104) < squared;
}

extern "C" bool fn_024d9484(char* self) {
    float radius = **(float**)(self + 44);
    float squared = radius * radius;
    return *(float*)(self + 104) < squared;
}

extern "C" bool fn_024d9ec8(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_024da03c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024da048(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024da054(void* p) { return false; }

extern "C" bool fn_024da05c(void* p) { return false; }

extern "C" bool fn_024da064(void* p) { return true; }

extern "C" bool fn_024da06c(void* p) { return false; }

extern "C" bool fn_024da074(void* p) { return false; }

extern "C" bool fn_024da07c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_024da1e0(const void* object) {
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

extern "C" void* fn_024da1e8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_024da208(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024da210(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b2e4, data_1048b2e8, data_100ca888, Token,
                            data_10485ed8, data_10486e88, data_100ca878, Token, data_10485ed0,
                            data_10486d38, data_100ca868);

extern "C" bool fn_024da21c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
