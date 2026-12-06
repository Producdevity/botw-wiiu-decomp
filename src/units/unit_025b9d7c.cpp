#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_025b8c20(void* p) { return true; }

struct StatefulEntry;

extern "C" StatefulEntry* fn_0378af4c(void*);

extern "C" void fn_0378b19c(void*, void*);

extern "C" void fn_025b9a90(void** object) {
    if (fn_0378af4c(*object) != 0) {
        fn_0378b19c(*object, 0);
    }
}

extern "C" bool fn_025b9dd0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_025b9e14(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_025b9e58(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_025b9fcc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025b9fd8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025b9fe4(void* p) { return false; }

extern "C" bool fn_025b9fec(void* p) { return false; }

extern "C" bool fn_025b9ff4(void* p) { return true; }

extern "C" bool fn_025b9ffc(void* p) { return false; }

extern "C" bool fn_025ba004(void* p) { return false; }

extern "C" bool fn_025ba00c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_025ba490(const void* object) {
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

extern "C" void* fn_025ba498(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025ba4b8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025ba4c0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bd40, data_1048bd3c, data_100ec6d8, Token,
                            data_10485ed8, data_10486e88, data_100ec6c8, Token, data_10485ed0,
                            data_10486d38, data_100ec6b8);

extern "C" bool fn_025ba4cc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
