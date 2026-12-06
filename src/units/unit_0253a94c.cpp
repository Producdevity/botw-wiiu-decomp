#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0253a9a0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0253a9e4(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0253ab58(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0253ab64(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0253ab70(void* p) { return false; }

extern "C" bool fn_0253ab78(void* p) { return false; }

extern "C" bool fn_0253ab80(void* p) { return true; }

extern "C" bool fn_0253ab88(void* p) { return true; }

extern "C" bool fn_0253ab90(void* p) { return false; }

extern "C" bool fn_0253ab98(void* p) { return false; }

extern "C" bool fn_0253aba0(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0253ae94(const void* object) {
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

extern "C" void* fn_0253ae9c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0253aebc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0253aec4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b774, data_1048b770, data_100d8e30, Token,
                            data_10485ed8, data_10486e88, data_100d8e20, Token, data_10485ed0,
                            data_10486d38, data_100d8e10);

extern "C" bool fn_0253aed0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
