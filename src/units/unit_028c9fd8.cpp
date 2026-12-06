#include "botw/ghs_intrinsics.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/lookup_scalar.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_028c7198(void* p) { return true; }

extern "C" void fn_028c71a0() {}

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037b7d90(void*, unsigned);

struct DualInterfaceObject;

extern "C" void fn_039883bc(DualInterfaceObject*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_039883bc((DualInterfaceObject*)((char*)object + 0xA4), 2U);
        fn_037b7d90(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_028c7314(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_028ca220(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_028ca264(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_028ca2a8(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_028ca310(void* owner, const unsigned char* input, const void* key) {
    return lookup_copy::store_scalar<4>(owner, input, key);
}

extern "C" bool fn_028ca470(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028ca47c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028ca488(void* p) { return false; }

extern "C" bool fn_028ca490(void* p) { return false; }

extern "C" bool fn_028ca498(void* p) { return true; }

extern "C" bool fn_028ca4a0(void* p) { return false; }

extern "C" bool fn_028ca4a8(void* p) { return false; }

extern "C" bool fn_028ca4b0(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_028caa80(const void* object) {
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

extern "C" void* fn_028caa88(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028caaa8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028caab0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048db54, data_1048db50, data_10158430, Token,
                            data_10485ed8, data_10486e88, data_10158420, Token, data_10485ed0,
                            data_10486d38, data_10158410);

extern "C" bool fn_028caabc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
