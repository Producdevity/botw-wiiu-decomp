#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_025bee8c(void* p) { return true; }

extern "C" int fn_0378db34(void*);

extern "C" int fn_02b68d54(void*, void*, float);

struct Opaque_fn_025bf414 {
    void* owner;
    unsigned char unknown_4[60];
    float* value;
};

extern "C" int fn_025bf414(void* context, void* key) {
    int result = 0;
    Opaque_fn_025bf414* object = (Opaque_fn_025bf414*)context;
    if (fn_0378db34(key)) {
        result = fn_02b68d54(object->owner, key, *object->value);
    }
    return result;
}

extern "C" bool fn_025c1444(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_025c15b8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025c15c4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025c15d0(void* p) { return false; }

extern "C" bool fn_025c15d8(void* p) { return false; }

extern "C" bool fn_025c15e0(void* p) { return true; }

extern "C" bool fn_025c15e8(void* p) { return false; }

extern "C" bool fn_025c15f0(void* p) { return false; }

extern "C" bool fn_025c15f8(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_025c18a8(const void* object) {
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

extern "C" void* fn_025c18b0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025c18d0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025c18d8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bd70, data_1048bd6c, data_100ed1cc, Token,
                            data_10485ed8, data_10486e88, data_100ed1bc, Token, data_10485ed0,
                            data_10486d38, data_100ed1ac);

extern "C" bool fn_025c18e4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
