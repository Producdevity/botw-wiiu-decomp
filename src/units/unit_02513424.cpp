#include "botw/runtime_type_chain.h"

extern "C" bool fn_0251219c(void* p) { return true; }

extern "C" bool fn_02512408(void* p) { return true; }

extern "C" bool fn_02513498(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025134a4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025134b0(void* p) { return false; }

extern "C" bool fn_025134b8(void* p) { return false; }

extern "C" bool fn_025134c0(void* p) { return true; }

extern "C" bool fn_025134c8(void* p) { return false; }

extern "C" bool fn_025134d0(void* p) { return false; }

extern "C" bool fn_025134d8(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_025134f0(const void* object) {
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

extern "C" void* fn_025134f8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02513518(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02513520(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b61c, data_1048b618, data_100d46dc, Token,
                            data_10485ed8, data_10486e88, data_100d46cc, Token, data_10485ed0,
                            data_10486d38, data_100d46bc);

extern "C" bool fn_0251352c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
