#include "botw/lookup_copy.h"
#include "botw/lookup_scalar.h"
#include "botw/runtime_type_chain.h"

extern "C" int fn_0260e7f8(void* object) {
    char* field = *(char**)object + 1079;
    unsigned char flag = *field;
    return flag != 0;
}

extern "C" void fn_025348c4(void*);

extern "C" void fn_0260e940(void*);

extern "C" void fn_0260ebc0(void*);

extern "C" void fn_0260fb00(void*);

extern "C" void fn_02610a90(void* object) {
    fn_0260e940(object);
    fn_025348c4(object);
    fn_0260ebc0(object);
    fn_0260fb00(object);
}

extern "C" void fn_02535768(void*);

extern "C" void fn_0344bafc(void*);

extern "C" void* fn_037966a8(void*);

extern "C" void fn_026110f8(void** object) {
    void* resource;

    resource = fn_037966a8(*object);
    if (resource != 0) {
        fn_0344bafc(resource);
    }
    fn_02535768(object);
}

extern "C" bool fn_02612b94(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02612bfc(void* owner, const unsigned char* input, const void* key) {
    return lookup_copy::store_scalar<4>(owner, input, key);
}

extern "C" bool fn_02612d5c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02612d68(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02612d74(void* p) { return false; }

extern "C" bool fn_02612d7c(void* p) { return false; }

extern "C" bool fn_02612d84(void* p) { return true; }

extern "C" bool fn_02612d8c(void* p) { return false; }

extern "C" bool fn_02612d94(void* p) { return false; }

extern "C" bool fn_02612d9c(void* p) { return true; }

extern "C" unsigned fn_0261304c(void* p) { return *(unsigned*)((char*)p + 24); }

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

extern "C" void* fn_02613054(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02613074(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048bf80, data_1048bf7c, data_100f67c0, Pointer,
                            data_1048b5c8, data_1048b5cc, data_100f67a0, Pointer, data_10485ed8,
                            data_10486e88, data_100f6728, Pointer, data_10485ed0, data_10486d38,
                            data_100f6718);

extern "C" bool fn_02613088(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" bool fn_02613184(void* p) { return false; }
