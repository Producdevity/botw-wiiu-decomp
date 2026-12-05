#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0315a034(void*, const void*);

extern "C" unsigned char data_10287f8c[];

extern "C" void* fn_03159dcc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_0315a034(storage, arg);
    *(const void**)((char*)storage + 12) = data_10287f8c;
    return storage;
}

extern "C" void fn_0315a098(void* object, unsigned flags);

extern "C" void fn_03159e30(void* object, unsigned flags) {
    teardown::destroy<fn_0315a098, 0, 0>(object, flags);
}

extern "C" unsigned data_1054b550;

extern "C" float data_1054b554;

extern "C" float data_1054b558;

extern "C" unsigned data_1054b55c;

extern "C" const float data_10287f84;

extern "C" const float data_10287f88;

extern "C" void fn_03159e84() {
    data_1054b550 = 0;
    data_1054b554 = data_10287f84;
    data_1054b558 = data_10287f88;
    data_1054b55c = 0x8004efu;
}

extern "C" bool fn_03159ec4(void* p) { return false; }

extern "C" bool fn_03159ecc(void* p) { return false; }

extern "C" bool fn_03159ed4(void* p) { return true; }

extern "C" bool fn_03159ee0(void* p) { return true; }

extern "C" unsigned fn_03159efc(void* p) { return *(unsigned*)((char*)p + 24); }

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

extern "C" void* fn_03159f04(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_03159f24(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104901b4, data_1049267c, data_10287f74, Pointer,
                            data_1048b1e4, data_1048b1e8, data_10287f64, Pointer, data_10485ed8,
                            data_10486e88, data_10287f54, Pointer, data_10485ed0, data_10486d38,
                            data_10287f44);

extern "C" bool fn_03159f38(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
