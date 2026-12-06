#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_025583a0(void* p) { return (char*)p + 40; }

extern "C" bool fn_025585cc(void* p) { return true; }

struct Vec3 {
    int x, y, z;
};
extern "C" void fn_02559684(Vec3* out, char* self) { *out = **(Vec3**)(self + 76); }

extern "C" bool fn_025597c4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02559808(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0255997c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02559988(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02559994(void* p) { return false; }

extern "C" bool fn_0255999c(void* p) { return false; }

extern "C" bool fn_025599a4(void* p) { return true; }

extern "C" bool fn_025599ac(void* p) { return false; }

extern "C" bool fn_025599b4(void* p) { return false; }

extern "C" bool fn_025599bc(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02559cb0(const void* object) {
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

extern "C" void* fn_02559cb8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02559cd8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02559ce0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b8fc, data_1048b8f8, data_100de220, Token,
                            data_10485ed8, data_10486e88, data_100de210, Token, data_10485ed0,
                            data_10486d38, data_100de200);

extern "C" bool fn_02559cec(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
