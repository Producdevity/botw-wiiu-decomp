#include "botw/lookup_scalar.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_025dbfbc(void* p) { return true; }

extern "C" bool fn_025dda88(void* owner, const unsigned* input, const void* key) {
    return lookup_copy::store_scalar<1>(owner, input, key);
}

extern "C" bool fn_025ddadc(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_025ddc50(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025ddc5c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025ddc68(void* p) { return false; }

extern "C" bool fn_025ddc70(void* p) { return false; }

extern "C" bool fn_025ddc78(void* p) { return true; }

extern "C" bool fn_025ddc80(void* p) { return false; }

extern "C" bool fn_025ddc88(void* p) { return false; }

extern "C" bool fn_025ddc90(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_025ddf40(const void* object) {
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

extern "C" void* fn_025ddf48(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025ddf68(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025ddf70(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bdf0, data_1048bdec, data_100f0114, Token,
                            data_10485ed8, data_10486e88, data_100f0104, Token, data_10485ed0,
                            data_10486d38, data_100f00f4);

extern "C" bool fn_025ddf7c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
