#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_028a67e0(void*, const void*);

extern "C" unsigned char data_10112024[];

extern "C" void* fn_026c7cac(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(196);
        if (!storage)
            return storage;
    }
    fn_028a67e0(storage, arg);
    *(const void**)((char*)storage + 12) = data_10112024;
    return storage;
}

extern "C" void fn_028a6850(void* object, unsigned flags);

extern "C" void fn_026c7d10(void* object, unsigned flags) {
    teardown::destroy<fn_028a6850, 0, 0>(object, flags);
}

extern "C" bool fn_026c7edc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026c7ee8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026c7ef4(void*) { return false; }

extern "C" bool fn_026c7efc(void*) { return false; }

extern "C" bool fn_026c7f04(void* p) { return true; }

extern "C" bool fn_026c7f0c(void* p) { return false; }

extern "C" bool fn_026c7f14(void* p) { return false; }

extern "C" bool fn_026c7f1c(void*) { return true; }

extern "C" void fn_026c7f24(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_026c7f34(const void* object) {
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

extern "C" void* fn_026c7f3c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026c7f5c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026c7f64(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048c654, data_1048c658, data_1011200c, Pointer,
                            data_1048c64c, data_1048c650, data_10111ffc, Pointer, data_1048b5e0,
                            data_1048b5e4, data_10111fdc, Token, data_10485ed8, data_10486e88,
                            data_10111fcc, Token, data_10485ed0, data_10486d38, data_10111fbc);

extern "C" bool fn_026c7fdc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
