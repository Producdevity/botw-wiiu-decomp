#include "botw/runtime_type_chain.h"

extern "C" bool fn_025aee4c(void* p) { return false; }

extern "C" bool fn_025aee54(void* p) { return false; }

extern "C" bool fn_025aee5c(void* p) { return true; }

extern "C" bool fn_025aee64(void* p) { return false; }

extern "C" bool fn_025aee6c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_025aee84(const void* object) {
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

extern "C" void* fn_025aee8c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025aeeac(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025aeeb4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" int fn_025aeec0(void* object) { return (*(unsigned char*)((char*)object + 11)) & 1; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048bce8, data_1048bcec, data_100eb36c, Pointer,
                            data_1048bce0, data_1048bce4, data_100eb34c, Pointer, data_10485ed8,
                            data_10486e88, data_100eb33c, Pointer, data_10485ed0, data_10486d38,
                            data_100eb32c);

extern "C" bool fn_025aef30(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
