#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_028506b8(void* object, unsigned flags);

extern "C" void fn_02851224(void* object, unsigned flags) {
    teardown::destroy<fn_028506b8, 0, 0>(object, flags);
}

extern "C" bool fn_02851878(void* p) { return false; }

extern "C" bool fn_02851880(void* p) { return false; }

extern "C" bool fn_02851888(void* p) { return true; }

extern "C" bool fn_02851890(void* p) { return false; }

extern "C" bool fn_02851898(void* p) { return false; }

extern "C" bool fn_028518a0(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_028518b8(const void* object) {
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

extern "C" void* fn_028518c0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028518e0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028518e8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d680, data_1048d684, data_101462c4, Pointer,
                            data_1048b248, data_1048b244, data_101462b4, Pointer, data_10485ed8,
                            data_10486e88, data_101462a4, Pointer, data_10485ed0, data_10486d38,
                            data_10146294);

extern "C" bool fn_028519bc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
