#include "botw/runtime_type_chain.h"

extern "C" bool fn_0265dc04(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0265dc10(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0265dc1c(void* p) { return false; }

extern "C" bool fn_0265dc24(void* p) { return false; }

extern "C" bool fn_0265dc2c(void* p) { return true; }

extern "C" bool fn_0265dc34(void* p) { return false; }

extern "C" bool fn_0265dc3c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0265dc54(const void* object) {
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

extern "C" void* fn_0265dc5c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0265dc7c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0265dc84(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c280, data_1048c284, data_10102ae0, Pointer,
                            data_1048c278, data_1048c27c, data_10102ac0, Pointer, data_10485ed8,
                            data_10486e88, data_10102ab0, Pointer, data_10485ed0, data_10486d38,
                            data_10102aa0);

extern "C" bool fn_0265dc90(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
