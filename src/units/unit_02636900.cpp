#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0263aed8(void*, const void*);

extern "C" unsigned char data_100fc5b8[];

extern "C" void* fn_02636784(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    fn_0263aed8(storage, arg);
    *(const void**)((char*)storage + 12) = data_100fc5b8;
    return storage;
}

extern "C" void fn_0263af4c(void* object, unsigned flags);

extern "C" void fn_026367e8(void* object, unsigned flags) {
    teardown::destroy<fn_0263af4c, 0, 0>(object, flags);
}

extern "C" unsigned data_104d8108;

extern "C" float data_104d810c;

extern "C" float data_104d8110;

extern "C" unsigned data_104d8114;

extern "C" const float data_100fc5b0;

extern "C" const float data_100fc5b4;

extern "C" void fn_02636900() {
    data_104d8108 = 0;
    data_104d810c = data_100fc5b0;
    data_104d8110 = data_100fc5b4;
    data_104d8114 = 0x8004efu;
}

extern "C" bool fn_02636940(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0263694c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02636958(void*) { return false; }

extern "C" bool fn_02636960(void*) { return false; }

extern "C" bool fn_02636968(void* p) { return true; }

extern "C" bool fn_02636970(void* p) { return false; }

extern "C" bool fn_02636978(void* p) { return false; }

extern "C" bool fn_02636980(void*) { return true; }

extern "C" void fn_02636988(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02636998(const void* object) {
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

extern "C" void* fn_026369a0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026369c0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026369c8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c0ec, data_1048c0f0, data_100fc598, Pointer,
                            data_1048c0e4, data_1048c0e8, data_100fc588, Pointer, data_10485ed8,
                            data_10486e88, data_100fc578, Pointer, data_10485ed0, data_10486d38,
                            data_100fc568);

extern "C" bool fn_026369d4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
