#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_025f7c20(void* p) { return true; }

extern "C" bool fn_025f863c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_025f8680(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_025f87f4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025f8800(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025f880c(void* p) { return false; }

extern "C" bool fn_025f8814(void* p) { return false; }

extern "C" bool fn_025f881c(void* p) { return true; }

extern "C" bool fn_025f8824(void* p) { return false; }

extern "C" bool fn_025f882c(void* p) { return false; }

extern "C" bool fn_025f8834(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_025f8b28(const void* object) {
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

extern "C" void* fn_025f8b30(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025f8b50(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025f8b58(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bc6c, data_1048bc68, data_100f2ef8, Token,
                            data_10485ed8, data_10486e88, data_100f2ee8, Token, data_10485ed0,
                            data_10486d38, data_100f2ed8);

extern "C" bool fn_025f8b64(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
