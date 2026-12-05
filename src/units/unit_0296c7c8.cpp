#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0296b948(void*, const void*);

extern "C" unsigned char data_101705c4[];

extern "C" void* fn_0296c4f4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(104);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0296b948(storage, a);
    *(const void**)((char*)storage + 12) = data_101705c4;
    *(unsigned*)((char*)storage + 96) = 0;
    *(unsigned char*)((char*)storage + 100) = 0;
    return storage;
}

extern "C" void fn_0296b9e8(void* object, unsigned flags);

extern "C" void fn_0296c564(void* object, unsigned flags) {
    teardown::destroy<fn_0296b9e8, 0, 0>(object, flags);
}

extern "C" bool fn_0296c7fc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0296c808(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0296c814(void*) { return false; }

extern "C" bool fn_0296c81c(void*) { return false; }

extern "C" bool fn_0296c824(void* p) { return true; }

extern "C" bool fn_0296c82c(void* p) { return false; }

extern "C" bool fn_0296c834(void* p) { return false; }

extern "C" bool fn_0296c83c(void*) { return true; }

extern "C" void fn_0296c844(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0296c854(const void* object) {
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

extern "C" void* fn_0296c85c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0296c87c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0296c884(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048e224, data_1048e228, data_101705a4, Pointer,
                            data_1048e21c, data_1048e220, data_10170594, Pointer, data_1048e214,
                            data_1048e218, data_10170584, Token, data_10485ed8, data_10486e88,
                            data_10170574, Token, data_10485ed0, data_10486d38, data_10170564);

extern "C" bool fn_0296c890(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
