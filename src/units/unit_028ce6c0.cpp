#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

typedef unsigned int u32;

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037b7d90(void*, unsigned);

struct DualInterfaceObject;

extern "C" void fn_039883bc(DualInterfaceObject*, unsigned);

namespace {
struct Object {
    char unknown_0[0xEC];
    char member_EC[0x18];
    char member_104[0x5C];
    char member_160[0x18];
    char member_178[0x5C];
    char member_1D4[0x20];
    char member_1F4[0x20];
};
} // namespace

extern "C" void fn_028cad88(void* object, u32 flags) {
    if (object != 0) {
        fn_039883bc((DualInterfaceObject*)((Object*)object)->member_1F4, 2U);
        fn_039883bc((DualInterfaceObject*)((Object*)object)->member_1D4, 2U);
        if (((Object*)object)->member_160 != 0) {
            fn_039883bc((DualInterfaceObject*)((Object*)object)->member_178, 2U);
        }
        if (((Object*)object)->member_EC != 0) {
            fn_039883bc((DualInterfaceObject*)((Object*)object)->member_104, 2U);
        }
        fn_037b7d90(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void fn_028ccd7c(void* p, float* out) {
    const char* q = *(const char* const*)((const char*)p + 144);
    out[0] = *(const float*)(q + 0);
    out[1] = *(const float*)(q + 4);
    out[2] = *(const float*)(q + 8);
}

extern "C" bool fn_028cce58(char* self) {
    return *(unsigned*)(self + 184) >= **(unsigned**)(self + 32);
}

extern "C" void fn_03798de0(int);

extern "C" void fn_028cce74(void* object) { fn_03798de0(*(int*)object); }

extern "C" bool fn_028ce924(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_028ce968(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_028ce9ac(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_028ceb20(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028ceb2c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028ceb38(void* p) { return false; }

extern "C" bool fn_028ceb40(void* p) { return false; }

extern "C" bool fn_028ceb48(void* p) { return true; }

extern "C" bool fn_028ceb50(void* p) { return false; }

extern "C" bool fn_028ceb58(void* p) { return false; }

extern "C" bool fn_028ceb60(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_028cefe4(const void* object) {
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

extern "C" void* fn_028cefec(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028cf00c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028cf014(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048daa0, data_1048daa4, data_10158b3c, Token,
                            data_10485ed8, data_10486e88, data_10158b2c, Token, data_10485ed0,
                            data_10486d38, data_10158b1c);

extern "C" bool fn_028cf020(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
