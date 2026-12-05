#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_031593ec(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" void* fn_0315a034(void*, const void*);

extern "C" unsigned char data_10287a2c[];

extern "C" void* fn_0315942c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_0315a034(storage, arg);
    *(const void**)((char*)storage + 12) = data_10287a2c;
    return storage;
}

extern "C" void fn_0315a098(void* object, unsigned flags);

extern "C" void fn_03159490(void* object, unsigned flags) {
    teardown::destroy<fn_0315a098, 0, 0>(object, flags);
}

extern "C" unsigned data_1054b510;

extern "C" float data_1054b514;

extern "C" float data_1054b518;

extern "C" unsigned data_1054b51c;

extern "C" const float data_10287a24;

extern "C" const float data_10287a28;

extern "C" void fn_031594e4() {
    data_1054b510 = 0;
    data_1054b514 = data_10287a24;
    data_1054b518 = data_10287a28;
    data_1054b51c = 0x8004efu;
}

extern "C" bool fn_03159524(void* p) { return false; }

extern "C" bool fn_0315952c(void* p) { return false; }

extern "C" bool fn_03159534(void* p) { return true; }

extern "C" bool fn_03159540(void* p) { return true; }

extern "C" unsigned fn_0315955c(void* p) { return *(unsigned*)((char*)p + 24); }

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

extern "C" void* fn_03159564(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_03159584(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b1ec, data_1048b1f0, data_10287a14, Pointer,
                            data_1048b1e4, data_1048b1e8, data_10287a04, Pointer, data_10485ed8,
                            data_10486e88, data_102879f4, Pointer, data_10485ed0, data_10486d38,
                            data_102879e4);

extern "C" bool fn_03159598(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
