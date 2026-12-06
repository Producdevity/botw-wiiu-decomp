#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02505c64(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" int fn_02505cb8() { return 1; }

extern "C" unsigned data_104ce130;

extern "C" float data_104ce134;

extern "C" float data_104ce138;

extern "C" unsigned data_104ce13c;

extern "C" const float data_100d1fe8;

extern "C" const float data_100d1fec;

extern "C" void fn_025065c8() {
    data_104ce130 = 0;
    data_104ce134 = data_100d1fe8;
    data_104ce138 = data_100d1fec;
    data_104ce13c = 0x8004efu;
}

extern "C" bool fn_02506608(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_0250664c(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_025067c0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025067cc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025067d8(void* p) { return false; }

extern "C" bool fn_025067e0(void* p) { return false; }

extern "C" bool fn_025067e8(void* p) { return true; }

extern "C" bool fn_025067f0(void* p) { return false; }

extern "C" bool fn_025067f8(void* p) { return false; }

extern "C" bool fn_02506800(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02506af4(const void* object) {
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

extern "C" void* fn_02506afc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02506b1c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02506b24(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b53c, data_1048b538, data_100d1f40, Token,
                            data_10485ed8, data_10486e88, data_100d1f30, Token, data_10485ed0,
                            data_10486d38, data_100d1f20);

extern "C" bool fn_02506b30(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
