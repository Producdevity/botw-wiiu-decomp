#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02678788(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_026788fc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02678908(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02678914(void* p) { return false; }

extern "C" bool fn_0267891c(void* p) { return false; }

extern "C" bool fn_02678924(void* p) { return true; }

extern "C" bool fn_0267892c(void* p) { return false; }

extern "C" bool fn_02678934(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02678a98(const void* object) {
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

extern "C" void* fn_02678aa0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02678ac0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02678ac8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c360, data_1048c35c, data_101068e0, Pointer,
                            data_1048c358, data_1048c354, data_101068d0, Pointer, data_10485ed8,
                            data_10486e88, data_101068c0, Pointer, data_10485ed0, data_10486d38,
                            data_101068b0);

extern "C" bool fn_02678b5c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

struct DualInterfaceObject;

extern "C" void fn_039883bc(DualInterfaceObject* object, unsigned flags);

extern "C" void fn_02678c58(void* object, unsigned flags) {
    if (object) {
        unsigned char* bytes = static_cast<unsigned char*>(object);
        fn_039883bc(reinterpret_cast<DualInterfaceObject*>(bytes + 0x1c), 2);
        fn_0378da14(object);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}
