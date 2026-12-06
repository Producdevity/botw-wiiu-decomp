#include "botw/teardown.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0274933c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02749390(void* p) { return true; }

extern "C" bool fn_02749f84(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0274a0f8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0274a104(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0274a110(void* p) { return false; }

extern "C" bool fn_0274a118(void* p) { return false; }

extern "C" bool fn_0274a120(void* p) { return true; }

extern "C" bool fn_0274a128(void* p) { return false; }

extern "C" bool fn_0274a130(void* p) { return false; }

extern "C" bool fn_0274a138(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0274a29c(const void* object) {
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

extern "C" void* fn_0274a2a4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0274a2c4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0274a2cc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048cb30, data_1048cb2c, data_10123318, Token,
                            data_10485ed8, data_10486e88, data_10123308, Token, data_10485ed0,
                            data_10486d38, data_101232f8);

extern "C" bool fn_0274a2d8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
