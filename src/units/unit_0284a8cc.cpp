#include "botw/teardown.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02848cb0(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" int fn_02848d04() { return 1; }

namespace {
struct Inner {
    unsigned char unknown_0[0x7CC];
    int value;
};
} // namespace

extern "C" int fn_0284a644(void** object) {
    Inner* inner = (Inner*)*object;
    if (inner == 0 || inner->value == 0) {
        return 0;
    }
    return inner->value;
}

extern "C" bool fn_0284a940(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0284aab4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0284aac0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0284aacc(void* p) { return false; }

extern "C" bool fn_0284aad4(void* p) { return false; }

extern "C" bool fn_0284aadc(void* p) { return true; }

extern "C" bool fn_0284aae4(void* p) { return false; }

extern "C" bool fn_0284aaec(void* p) { return false; }

extern "C" bool fn_0284aaf4(void* p) { return true; }

extern "C" unsigned fn_0284ac58(void* p) { return *(unsigned*)((char*)p + 24); }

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

extern "C" void* fn_0284ac60(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0284ac80(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a240, data_1048b98c, data_10144848, Token,
                            data_10485ed8, data_10486e88, data_10144838, Token, data_10485ed0,
                            data_10486d38, data_10144828);

extern "C" bool fn_0284ac94(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
