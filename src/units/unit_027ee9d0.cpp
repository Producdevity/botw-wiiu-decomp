#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_032c205c(void*, const void*);

extern "C" unsigned char data_10138698[];

extern "C" void* fn_027ee5d0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(100);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_032c205c(storage, a);
    *(const void**)((char*)storage + 12) = data_10138698;
    *(unsigned*)((char*)storage + 80) = 0;
    *(unsigned*)((char*)storage + 84) = 0;
    *(unsigned*)((char*)storage + 88) = 0;
    *(unsigned*)((char*)storage + 92) = 0;
    *(unsigned*)((char*)storage + 96) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_027ee64c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_027ee6a0(void*, void*) { return true; }

extern "C" void fn_027ee910(void*) {}

extern "C" unsigned data_104e66a8;

extern "C" float data_104e66ac;

extern "C" float data_104e66b0;

extern "C" unsigned data_104e66b4;

extern "C" const float data_10138690;

extern "C" const float data_10138694;

extern "C" void fn_027ee9d0() {
    data_104e66a8 = 0;
    data_104e66ac = data_10138690;
    data_104e66b0 = data_10138694;
    data_104e66b4 = 0x8004efu;
}

extern "C" bool fn_027eea10(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_027eea1c(void*) { return false; }

extern "C" bool fn_027eea24(void*) { return false; }

extern "C" bool fn_027eea2c(void* p) { return true; }

extern "C" bool fn_027eea34(void* p) { return false; }

extern "C" bool fn_027eea3c(void* p) { return false; }

extern "C" bool fn_027eea44(void*) { return true; }

extern "C" void fn_027eea4c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_027eea5c(const void* object) {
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

extern "C" void* fn_027eea64(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027eea84(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027eea8c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d0b0, data_1048d0b4, data_101385fc, Pointer,
                            data_1048d0a8, data_1048d0ac, data_101385ec, Pointer, data_10485ed8,
                            data_10486e88, data_101385dc, Pointer, data_10485ed0, data_10486d38,
                            data_101385cc);

extern "C" bool fn_027eea98(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
