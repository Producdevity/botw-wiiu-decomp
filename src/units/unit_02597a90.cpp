#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_025963e8(void* p) { return true; }

extern "C" bool fn_025963f0(void* p) { return false; }

extern "C" bool fn_025963f8(void* p) { return false; }

extern "C" bool fn_02596400(void* p) { return false; }

extern "C" bool fn_02596408(void* p) { return false; }

extern "C" bool fn_02596410(void* p) { return false; }

extern "C" bool fn_02597cb8(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02597e2c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02597e38(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02597e44(void* p) { return false; }

extern "C" bool fn_02597e4c(void* p) { return false; }

extern "C" bool fn_02597e54(void* p) { return true; }

extern "C" bool fn_02597e5c(void* p) { return true; }

extern "C" bool fn_02597e64(void* p) { return false; }

extern "C" bool fn_02597e6c(void* p) { return false; }

extern "C" bool fn_02597e74(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02597fd8(const void* object) {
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

extern "C" void* fn_02597fe0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02598000(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02598008(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b288, data_1048b284, data_100e82a0, Token,
                            data_10485ed8, data_10486e88, data_100e8290, Token, data_10485ed0,
                            data_10486d38, data_100e8280);

extern "C" bool fn_02598014(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
