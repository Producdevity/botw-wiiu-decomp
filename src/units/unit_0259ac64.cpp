#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0259ae94(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_0259aed8(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0259b04c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0259b058(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0259b064(void* p) { return false; }

extern "C" bool fn_0259b06c(void* p) { return false; }

extern "C" bool fn_0259b074(void* p) { return true; }

extern "C" bool fn_0259b080(void* p) { return false; }

extern "C" bool fn_0259b088(void* p) { return false; }

extern "C" bool fn_0259b090(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0259b384(const void* object) {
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

extern "C" void* fn_0259b38c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0259b3ac(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0259b3b4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bc3c, data_1048bc38, data_100e89a8, Token,
                            data_10485ed8, data_10486e88, data_100e8998, Token, data_10485ed0,
                            data_10486d38, data_100e8988);

extern "C" bool fn_0259b3c0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
