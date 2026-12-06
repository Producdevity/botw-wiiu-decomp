#include "botw/runtime_type_chain.h"

extern "C" int fn_028303c4() { return 1; }

extern "C" void fn_028303cc() {}

extern "C" void fn_028303d0() {}

extern "C" void fn_028303d4() {}

extern "C" bool fn_02831d0c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02831d18(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02831d24(void* p) { return false; }

extern "C" bool fn_02831d2c(void* p) { return false; }

extern "C" bool fn_02831d34(void* p) { return true; }

extern "C" bool fn_02831d3c(void* p) { return false; }

extern "C" bool fn_02831d44(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02831d5c(const void* object) {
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

extern "C" void* fn_02831d64(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02831d84(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02831d8c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_02831d98(void* p) { return (char*)p + 16; }

extern "C" void* fn_02831da0(void* p) { return (char*)p + 16; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d4a4, data_1048d4a8, data_10140cf4, Pointer,
                            data_10486fb0, data_1048d4a0, data_10140bf4, Pointer, data_10485ed8,
                            data_10486e88, data_10140be4, Pointer, data_10485ed0, data_10486d38,
                            data_10140bd4);

extern "C" bool fn_02831da8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
