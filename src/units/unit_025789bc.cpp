#include "botw/teardown.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_025772c0(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02577314(void* p) { return true; }

extern "C" bool fn_02578c20(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02578d94(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02578da0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02578dac(void* p) { return false; }

extern "C" bool fn_02578db4(void* p) { return false; }

extern "C" bool fn_02578dbc(void* p) { return true; }

extern "C" bool fn_02578dc4(void* p) { return false; }

extern "C" bool fn_02578dcc(void* p) { return false; }

extern "C" bool fn_02578dd4(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02578f38(const void* object) {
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

extern "C" void* fn_02578f40(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02578f60(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02578f68(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048baf8, data_1048baf4, data_100e3c08, Token,
                            data_10485ed8, data_10486e88, data_100e3bf8, Token, data_10485ed0,
                            data_10486d38, data_100e3be8);

extern "C" bool fn_02578f74(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
