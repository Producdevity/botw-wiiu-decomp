#include "botw/runtime_type_chain.h"

extern "C" bool fn_028c5004(const unsigned char*) { return false; }

extern "C" bool fn_028c5014(void* p) { return true; }

extern "C" const float data_10157de8;

extern "C" float fn_028c501c(void* p) { return data_10157de8; }

typedef unsigned* (*Getter)(void*);

extern "C" bool fn_028c67bc(void* self, void* object) {
    return *((Getter)(*(void* const* const*)object)[9])(object) == 50331655u;
}

extern "C" bool fn_028c705c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028c7068(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028c7074(void* p) { return false; }

extern "C" bool fn_028c707c(void* p) { return true; }

extern "C" bool fn_028c7084(void* p) { return false; }

extern "C" bool fn_028c708c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_028c70a0(const void* object) {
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

extern "C" void* fn_028c70a8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028c70c8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028c70d0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048dae0, data_1048dae4, data_10157fbc, Token,
                            data_10485ed8, data_10486e88, data_10157fac, Token, data_10485ed0,
                            data_10486d38, data_10157f9c);

extern "C" bool fn_028c70dc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
