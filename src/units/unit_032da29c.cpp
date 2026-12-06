#include "botw/runtime_type_chain.h"

extern "C" bool fn_032d970c(void* p) { return true; }

extern "C" bool fn_032da3e8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032da3f4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032da400(void* p) { return false; }

extern "C" bool fn_032da408(void* p) { return false; }

extern "C" bool fn_032da410(void* p) { return true; }

extern "C" bool fn_032da418(void* p) { return false; }

extern "C" bool fn_032da420(void* p) { return false; }

extern "C" bool fn_032da428(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_032da440(const void* object) {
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

extern "C" void* fn_032da448(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_032da468(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_032da470(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104901cc, data_10492d78, data_102aa4f0, Token,
                            data_10485ed8, data_10486e88, data_102aa4e0, Token, data_10485ed0,
                            data_10486d38, data_102aa4d0);

extern "C" bool fn_032da47c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
