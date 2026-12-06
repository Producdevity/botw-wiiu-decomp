#include "botw/runtime_type_chain.h"

extern "C" int fn_027140cc(void* p) { return 12; }

extern "C" bool fn_02714938(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02714944(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02714950(void* p) { return false; }

extern "C" bool fn_02714958(void* p) { return false; }

extern "C" bool fn_02714960(void* p) { return true; }

extern "C" bool fn_02714968(void* p) { return false; }

extern "C" bool fn_02714970(void* p) { return false; }

extern "C" bool fn_02714978(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02714990(const void* object) {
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

extern "C" void* fn_02714998(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027149b8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027149c0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c874, data_1048c878, data_1011b7e0, Token,
                            data_10485ed8, data_10486e88, data_1011b7d0, Token, data_10485ed0,
                            data_10486d38, data_1011b7c0);

extern "C" bool fn_027149cc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
