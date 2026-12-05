#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0315a034(void*, const void*);

extern "C" unsigned char data_10287b84[];

extern "C" void* fn_03159694(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_0315a034(storage, arg);
    *(const void**)((char*)storage + 12) = data_10287b84;
    return storage;
}

extern "C" void fn_0315a098(void* object, unsigned flags);

extern "C" void fn_031596f8(void* object, unsigned flags) {
    teardown::destroy<fn_0315a098, 0, 0>(object, flags);
}

extern "C" unsigned data_1054b520;

extern "C" float data_1054b524;

extern "C" float data_1054b528;

extern "C" unsigned data_1054b52c;

extern "C" const float data_10287b7c;

extern "C" const float data_10287b80;

extern "C" void fn_0315974c() {
    data_1054b520 = 0;
    data_1054b524 = data_10287b7c;
    data_1054b528 = data_10287b80;
    data_1054b52c = 0x8004efu;
}

extern "C" bool fn_0315978c(void* p) { return false; }

extern "C" bool fn_03159794(void* p) { return false; }

extern "C" bool fn_0315979c(void* p) { return true; }

extern "C" bool fn_031597a8(void* p) { return true; }

extern "C" unsigned fn_031597c4(void* p) { return *(unsigned*)((char*)p + 24); }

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

extern "C" void* fn_031597cc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_031597ec(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104901a8, data_10492670, data_10287b6c, Pointer,
                            data_1048b1e4, data_1048b1e8, data_10287b5c, Pointer, data_10485ed8,
                            data_10486e88, data_10287b4c, Pointer, data_10485ed0, data_10486d38,
                            data_10287b3c);

extern "C" bool fn_03159800(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
