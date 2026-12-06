#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02894aec(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02894b40(void* p) { return true; }

extern "C" bool fn_02894fdc(void* p) { return false; }

extern "C" bool fn_02894fe4(void* p) { return false; }

extern "C" bool fn_02894fec(void* p) { return true; }

extern "C" bool fn_02894ff4(void* p) { return false; }

extern "C" bool fn_02894ffc(void* p) { return false; }

extern "C" bool fn_02895004(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02895010(const void* object) {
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

extern "C" void* fn_02895018(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02895038(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02895040(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02895138(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d97c, data_1048d978, data_101505fc, Pointer,
                            data_1048b1b4, data_1048b1b8, data_101505ec, Pointer, data_10485ed8,
                            data_10486e88, data_101505dc, Pointer, data_10485ed0, data_10486d38,
                            data_101505cc);

extern "C" bool fn_02895140(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
