#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/lookup_scalar.h"
#include "botw/runtime_type_chain.h"

typedef int s32;

extern "C" void fn_02b41780(void*, void*);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" s32 data_1012d7b8;

extern "C" void fn_02790b20(void** object) {
    fn_02b41780(*object, 0);
    fn_037b8284(object, &data_1012d7b8, 0);
}

extern "C" bool fn_02793664(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_027936a8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_027936ec(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02793730(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_02793774(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_027937dc(void* owner, const unsigned char* input, const void* key) {
    return lookup_copy::store_scalar<4>(owner, input, key);
}

extern "C" bool fn_027939d4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027939e0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027939ec(void* p) { return false; }

extern "C" bool fn_027939f4(void* p) { return false; }

extern "C" bool fn_027939fc(void* p) { return true; }

extern "C" bool fn_02793a04(void* p) { return true; }

extern "C" bool fn_02793a0c(void* p) { return false; }

extern "C" bool fn_02793a14(void* p) { return false; }

extern "C" bool fn_02793a1c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0279430c(const void* object) {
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

extern "C" void* fn_02794314(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02794334(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0279433c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ce14, data_1048ce18, data_1012d754, Token,
                            data_10485ed8, data_10486e88, data_1012d744, Token, data_10485ed0,
                            data_10486d38, data_1012d734);

extern "C" bool fn_02794348(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
