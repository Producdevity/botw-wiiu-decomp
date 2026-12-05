#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

typedef int s32;

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037b7d90(void*, unsigned);

struct DualInterfaceObject;

extern "C" void fn_039883bc(DualInterfaceObject*, unsigned);

namespace {
struct Object {
    char padding_1E0[0x1E0];
    char dual_interface;
};
} // namespace

extern "C" void fn_0262c400(void* object, s32 flags) {
    if (object != 0) {
        fn_039883bc((DualInterfaceObject*)&((Object*)object)->dual_interface, 2U);
        fn_037b7d90(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0262eeb8(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

extern "C" bool fn_0262ef0c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0262ef50(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_0262ef94(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0262f108(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0262f114(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0262f120(void* p) { return false; }

extern "C" bool fn_0262f128(void* p) { return false; }

extern "C" bool fn_0262f130(void* p) { return true; }

extern "C" bool fn_0262f138(void* p) { return false; }

extern "C" bool fn_0262f140(void* p) { return false; }

extern "C" bool fn_0262f148(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0262f5cc(const void* object) {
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
    unsigned char storage[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_0262f5d4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0262f5f4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0262f5fc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c0a8, data_1048c0a4, data_100fb4a8, Token,
                            data_10485ed8, data_10486e88, data_100fb498, Token, data_10485ed0,
                            data_10486d38, data_100fb488);

extern "C" bool fn_0262f7c4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
