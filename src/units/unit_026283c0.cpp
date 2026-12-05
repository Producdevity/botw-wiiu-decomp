#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_026282ec(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0315a034(void*, const void*);

extern "C" unsigned char data_100fa390[];

extern "C" void* fn_026282f4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_0315a034(storage, arg);
    *(const void**)((char*)storage + 12) = data_100fa390;
    return storage;
}

extern "C" void fn_0315a098(void* object, unsigned flags);

extern "C" void fn_02628358(void* object, unsigned flags) {
    teardown::destroy<fn_0315a098, 0, 0>(object, flags);
}

extern "C" unsigned data_104d7710;

extern "C" float data_104d7714;

extern "C" float data_104d7718;

extern "C" unsigned data_104d771c;

extern "C" const float data_100fa388;

extern "C" const float data_100fa38c;

extern "C" void fn_026283c0() {
    data_104d7710 = 0;
    data_104d7714 = data_100fa388;
    data_104d7718 = data_100fa38c;
    data_104d771c = 0x8004efu;
}

extern "C" bool fn_02628400(void* p) { return false; }

extern "C" bool fn_02628408(void* p) { return false; }

extern "C" bool fn_02628410(void* p) { return true; }

extern "C" bool fn_02628418(void* p) { return true; }

extern "C" unsigned fn_02628430(void* p) { return *(unsigned*)((char*)p + 24); }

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

extern "C" void* fn_02628438(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02628458(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c054, data_1048c058, data_100fa378, Pointer,
                            data_1048b1e4, data_1048b1e8, data_100fa368, Pointer, data_10485ed8,
                            data_10486e88, data_100fa358, Pointer, data_10485ed0, data_10486d38,
                            data_100fa348);

extern "C" bool fn_0262846c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
