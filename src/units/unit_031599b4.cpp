#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0315a034(void*, const void*);

extern "C" unsigned char data_10287cdc[];

extern "C" void* fn_031598fc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_0315a034(storage, arg);
    *(const void**)((char*)storage + 12) = data_10287cdc;
    return storage;
}

extern "C" void fn_0315a098(void* object, unsigned flags);

extern "C" void fn_03159960(void* object, unsigned flags) {
    teardown::destroy<fn_0315a098, 0, 0>(object, flags);
}

extern "C" unsigned data_1054b530;

extern "C" float data_1054b534;

extern "C" float data_1054b538;

extern "C" unsigned data_1054b53c;

extern "C" const float data_10287cd4;

extern "C" const float data_10287cd8;

extern "C" void fn_031599b4() {
    data_1054b530 = 0;
    data_1054b534 = data_10287cd4;
    data_1054b538 = data_10287cd8;
    data_1054b53c = 0x8004efu;
}

extern "C" bool fn_031599f4(void* p) { return false; }

extern "C" bool fn_031599fc(void* p) { return false; }

extern "C" bool fn_03159a04(void* p) { return true; }

extern "C" bool fn_03159a10(void* p) { return true; }

extern "C" unsigned fn_03159a2c(void* p) { return *(unsigned*)((char*)p + 24); }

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

extern "C" void* fn_03159a34(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_03159a54(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104901ac, data_10492674, data_10287cc4, Pointer,
                            data_1048b1e4, data_1048b1e8, data_10287cb4, Pointer, data_10485ed8,
                            data_10486e88, data_10287ca4, Pointer, data_10485ed0, data_10486d38,
                            data_10287c94);

extern "C" bool fn_03159a68(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
