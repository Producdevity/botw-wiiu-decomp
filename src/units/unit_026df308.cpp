#include "botw/teardown.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025642f0(void*, const void*);

extern "C" unsigned char data_10115f30[];

extern "C" void* fn_026defa4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_025642f0(storage, arg);
    *(const void**)((char*)storage + 12) = data_10115f30;
    return storage;
}

extern "C" void fn_02564354(void* object, unsigned flags);

extern "C" void fn_026df008(void* object, unsigned flags) {
    teardown::destroy<fn_02564354, 0, 0>(object, flags);
}

extern "C" bool fn_026df35c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026df368(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026df374(void*) { return false; }

extern "C" bool fn_026df37c(void*) { return false; }

extern "C" bool fn_026df384(void* p) { return true; }

extern "C" bool fn_026df38c(void* p) { return false; }

extern "C" bool fn_026df394(void* p) { return false; }

extern "C" bool fn_026df39c(void*) { return true; }

extern "C" void fn_026df3a4(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_026df3b4(const void* object) {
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

extern "C" void* fn_026df3bc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026df3dc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026df3e4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_026df3f0(const unsigned char*) { return false; }
