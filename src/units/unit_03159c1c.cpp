#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0315a034(void*, const void*);

extern "C" unsigned char data_10287e34[];

extern "C" void* fn_03159b64(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_0315a034(storage, arg);
    *(const void**)((char*)storage + 12) = data_10287e34;
    return storage;
}

extern "C" void fn_0315a098(void* object, unsigned flags);

extern "C" void fn_03159bc8(void* object, unsigned flags) {
    teardown::destroy<fn_0315a098, 0, 0>(object, flags);
}

extern "C" unsigned data_1054b540;

extern "C" float data_1054b544;

extern "C" float data_1054b548;

extern "C" unsigned data_1054b54c;

extern "C" const float data_10287e2c;

extern "C" const float data_10287e30;

extern "C" void fn_03159c1c() {
    data_1054b540 = 0;
    data_1054b544 = data_10287e2c;
    data_1054b548 = data_10287e30;
    data_1054b54c = 0x8004efu;
}

extern "C" bool fn_03159c5c(void* p) { return false; }

extern "C" bool fn_03159c64(void* p) { return false; }

extern "C" bool fn_03159c6c(void* p) { return true; }

extern "C" bool fn_03159c78(void* p) { return true; }

extern "C" unsigned fn_03159c94(void* p) { return *(unsigned*)((char*)p + 24); }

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

extern "C" void* fn_03159c9c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_03159cbc(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104901b0, data_10492678, data_10287e1c, Pointer,
                            data_1048b1e4, data_1048b1e8, data_10287e0c, Pointer, data_10485ed8,
                            data_10486e88, data_10287dfc, Pointer, data_10485ed0, data_10486d38,
                            data_10287dec);

extern "C" bool fn_03159cd0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
