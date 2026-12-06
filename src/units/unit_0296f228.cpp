#include "botw/runtime_type_chain.h"

extern "C" bool fn_0296f450(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0296f45c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0296f468(void* p) { return false; }

extern "C" bool fn_0296f470(void* p) { return false; }

extern "C" bool fn_0296f478(void* p) { return true; }

extern "C" bool fn_0296f480(void* p) { return false; }

extern "C" bool fn_0296f488(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0296f4a0(const void* object) {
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

extern "C" void* fn_0296f4a8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0296f4c8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0296f4d0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c2bc, data_1048c2c0, data_1017094c, Token,
                            data_10485ed8, data_10486e88, data_1017093c, Token, data_10485ed0,
                            data_10486d38, data_10170904);

extern "C" bool fn_0296f4e0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
