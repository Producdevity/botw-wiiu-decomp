#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_028b644c(void* p) { return false; }

extern "C" int fn_028b6454(void* p) { return 8; }

extern "C" int fn_028b645c(void* p) { return 10; }

typedef int s32;

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037b7d90(void*, unsigned);

struct DualInterfaceObject;

extern "C" void fn_039883bc(DualInterfaceObject*, unsigned);

namespace {
struct Object {
    unsigned char unknown_0[0x6C];
    unsigned char dual_interface[1];
};
} // namespace

extern "C" void fn_028b66c0(void* object, s32 flags) {
    if (object != 0) {
        fn_039883bc((DualInterfaceObject*)((Object*)object)->dual_interface, 2U);
        fn_037b7d90(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_028b85d4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_028b8618(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_028b878c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028b8798(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028b87a4(void* p) { return false; }

extern "C" bool fn_028b87ac(void* p) { return false; }

extern "C" bool fn_028b87b4(void* p) { return true; }

extern "C" bool fn_028b87bc(void* p) { return false; }

extern "C" bool fn_028b87c4(void* p) { return false; }

extern "C" bool fn_028b87cc(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_028b8ac0(const void* object) {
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

extern "C" void* fn_028b8ac8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028b8ae8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028b8af0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048db08, data_1048db0c, data_1015607c, Token,
                            data_10485ed8, data_10486e88, data_1015606c, Token, data_10485ed0,
                            data_10486d38, data_1015605c);

extern "C" bool fn_028b8afc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
