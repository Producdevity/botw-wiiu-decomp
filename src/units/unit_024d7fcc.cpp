#include "botw/teardown.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_024d731c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_024d7370(void* p) { return true; }

extern "C" bool fn_024d8020(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_024d8194(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024d81a0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024d81ac(void* p) { return false; }

extern "C" bool fn_024d81b4(void* p) { return false; }

extern "C" bool fn_024d81bc(void* p) { return true; }

extern "C" bool fn_024d81c4(void* p) { return false; }

extern "C" bool fn_024d81cc(void* p) { return false; }

extern "C" bool fn_024d81d4(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_024d8338(const void* object) {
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

extern "C" void* fn_024d8340(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_024d8360(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024d8368(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b2e0, data_1048b2dc, data_100ca628, Token,
                            data_10485ed8, data_10486e88, data_100ca618, Token, data_10485ed0,
                            data_10486d38, data_100ca608);

extern "C" bool fn_024d8374(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
