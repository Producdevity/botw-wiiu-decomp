#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0275a270(void*, const void*);

extern "C" unsigned char data_10125760[];

extern "C" void* fn_02759400(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(100);
        if (!storage)
            return storage;
    }
    fn_0275a270(storage, arg);
    *(const void**)((char*)storage + 12) = data_10125760;
    return storage;
}

extern "C" void fn_0275a378(void* object, unsigned flags);

extern "C" void fn_02759464(void* object, unsigned flags) {
    teardown::destroy<fn_0275a378, 0, 0>(object, flags);
}

extern "C" unsigned data_104e2ad0;

extern "C" float data_104e2ad4;

extern "C" float data_104e2ad8;

extern "C" unsigned data_104e2adc;

extern "C" const float data_10125758;

extern "C" const float data_1012575c;

extern "C" void fn_02759918() {
    data_104e2ad0 = 0;
    data_104e2ad4 = data_10125758;
    data_104e2ad8 = data_1012575c;
    data_104e2adc = 0x8004efu;
}

extern "C" bool fn_02759958(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02759964(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02759970(void* p) { return false; }

extern "C" bool fn_02759978(void* p) { return false; }

extern "C" bool fn_02759980(void* p) { return true; }

extern "C" bool fn_02759988(void* p) { return false; }

extern "C" bool fn_02759990(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_027599a8(const void* object) {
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

extern "C" void* fn_027599b0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027599d0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027599d8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048cbc8, data_1048cbcc, data_10125730, Pointer,
                            data_1048cbc0, data_1048cbc4, data_10125720, Pointer, data_10485ed8,
                            data_10486e88, data_10125710, Pointer, data_10485ed0, data_10486d38,
                            data_10125700);

extern "C" bool fn_027599e4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
