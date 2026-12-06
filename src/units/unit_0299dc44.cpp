#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0299d284(void* p) { return false; }

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0299d35c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0299de6c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0299deb0(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0299e024(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0299e030(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0299e03c(void* p) { return false; }

extern "C" bool fn_0299e044(void* p) { return false; }

extern "C" bool fn_0299e04c(void* p) { return true; }

extern "C" bool fn_0299e054(void* p) { return false; }

extern "C" bool fn_0299e05c(void* p) { return false; }

extern "C" bool fn_0299e064(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0299e358(const void* object) {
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

extern "C" void* fn_0299e360(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0299e380(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0299e388(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e38c, data_1048e388, data_10176a38, Token,
                            data_10485ed8, data_10486e88, data_10176a28, Token, data_10485ed0,
                            data_10486d38, data_10176a18);

extern "C" bool fn_0299e394(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
