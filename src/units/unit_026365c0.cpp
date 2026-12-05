#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02722d70(void*, const void*);

extern "C" unsigned char data_100fc420[];

extern "C" void* fn_026364c0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(400);
        if (!storage)
            return storage;
    }
    fn_02722d70(storage, arg);
    *(const void**)((char*)storage + 12) = data_100fc420;
    return storage;
}

extern "C" void fn_02722ee0(void* object, unsigned flags);

extern "C" void fn_02636524(void* object, unsigned flags) {
    teardown::destroy<fn_02722ee0, 0, 0>(object, flags);
}

extern "C" unsigned data_104d80f8;

extern "C" float data_104d80fc;

extern "C" float data_104d8100;

extern "C" unsigned data_104d8104;

extern "C" const float data_100fc418;

extern "C" const float data_100fc41c;

extern "C" void fn_026365c0() {
    data_104d80f8 = 0;
    data_104d80fc = data_100fc418;
    data_104d8100 = data_100fc41c;
    data_104d8104 = 0x8004efu;
}

extern "C" bool fn_02636600(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_0263660c(void*) { return false; }

extern "C" bool fn_02636614(void*) { return false; }

extern "C" bool fn_0263661c(void* p) { return true; }

extern "C" bool fn_02636624(void* p) { return false; }

extern "C" bool fn_0263662c(void* p) { return false; }

extern "C" bool fn_02636634(void*) { return true; }

extern "C" void fn_0263663c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0263664c(const void* object) {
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
    unsigned char storage[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_02636654(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02636674(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0263667c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c0dc, data_1048c0e0, data_100fc408, Pointer,
                            data_1048c0d0, data_1048c0cc, data_100fc3f8, Pointer, data_10485ed8,
                            data_10486e88, data_100fc3e8, Pointer, data_10485ed0, data_10486d38,
                            data_100fc3d8);

extern "C" bool fn_02636688(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
