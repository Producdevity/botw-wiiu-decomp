#include "botw/lookup_payload.h"
#include "botw/lookup_scalar.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0279ed54(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_0279ed98(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0279eddc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_0279ee20(void* owner, const float* input, const void* key) {
    return lookup_copy::store_scalar<2>(owner, input, key);
}

extern "C" bool fn_0279ee74(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0279eedc(void* owner, const unsigned char* input, const void* key) {
    return lookup_copy::store_scalar<4>(owner, input, key);
}

extern "C" bool fn_0279f0d4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0279f0e0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0279f0ec(void* p) { return false; }

extern "C" bool fn_0279f0f4(void* p) { return false; }

extern "C" bool fn_0279f0fc(void* p) { return true; }

extern "C" bool fn_0279f104(void* p) { return false; }

extern "C" bool fn_0279f10c(void* p) { return false; }

extern "C" bool fn_0279f114(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0279fb0c(const void* object) {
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

extern "C" void* fn_0279fb14(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0279fb34(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0279fb3c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ce3c, data_1048ce38, data_1012e624, Token,
                            data_10485ed8, data_10486e88, data_1012e614, Token, data_10485ed0,
                            data_10486d38, data_1012e604);

extern "C" bool fn_0279fb48(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
