#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02586310(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" void fn_02586850(float* values, float value) { values[49] = value; }

extern "C" bool fn_02587578(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02587584(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02587590(void* p) { return false; }

extern "C" bool fn_02587598(void* p) { return false; }

extern "C" bool fn_025875a0(void* p) { return true; }

extern "C" bool fn_025875a8(void* p) { return false; }

extern "C" bool fn_025875b0(void* p) { return false; }

extern "C" bool fn_025875b8(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_025875d0(const void* object) {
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

extern "C" void* fn_025875d8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025875f8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02587600(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bb60, data_1048bb64, data_100e58e0, Token,
                            data_10485ed8, data_10486e88, data_100e58d0, Token, data_10485ed0,
                            data_10486d38, data_100e58c0);

extern "C" bool fn_0258760c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
