#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_026b3778(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" int fn_026b37cc() { return 1; }

extern "C" void fn_026b5cd8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_026b5cec(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_026b5d30(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_026b5d74(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_026b5ee8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026b5ef4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026b5f00(void* p) { return false; }

extern "C" bool fn_026b5f08(void* p) { return false; }

extern "C" bool fn_026b5f10(void* p) { return true; }

extern "C" bool fn_026b5f18(void* p) { return false; }

extern "C" bool fn_026b5f20(void* p) { return false; }

extern "C" bool fn_026b5f28(void* p) { return true; }

extern "C" unsigned fn_026b63ac(void* p) { return *(unsigned*)((char*)p + 24); }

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

extern "C" void* fn_026b63b4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026b63d4(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b2b4, data_1048b2b8, data_1010f688, Token,
                            data_10485ed8, data_10486e88, data_1010f678, Token, data_10485ed0,
                            data_10486d38, data_1010f668);

extern "C" bool fn_026b63e8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
