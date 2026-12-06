#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_025654ac(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02565500(void* p) { return true; }

extern "C" unsigned data_104d0e1c;

extern "C" float data_104d0e20;

extern "C" float data_104d0e24;

extern "C" unsigned data_104d0e28;

extern "C" const float data_100e12c8;

extern "C" const float data_100e12cc;

extern "C" void fn_02565de0() {
    data_104d0e1c = 0;
    data_104d0e20 = data_100e12c8;
    data_104d0e24 = data_100e12cc;
    data_104d0e28 = 0x8004efu;
}

extern "C" bool fn_02565e20(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02565e64(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02565fd8(void* p) { return false; }

extern "C" bool fn_02565fe0(void* p) { return false; }

extern "C" bool fn_02565fe8(void* p) { return true; }

extern "C" bool fn_02565ff0(void* p) { return false; }

extern "C" bool fn_02565ff8(void* p) { return false; }

extern "C" bool fn_02566000(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_025662f4(const void* object) {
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

extern "C" void* fn_025662fc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0256631c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02566324(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ba50, data_1048ba54, data_100e11d0, Token,
                            data_10485ed8, data_10486e88, data_100e11c0, Token, data_10485ed0,
                            data_10486d38, data_100e11b0);

extern "C" bool fn_02566498(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
