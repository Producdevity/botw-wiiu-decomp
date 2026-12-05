#include "botw/teardown.h"

extern "C" int data_1013a118;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0280ac24(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_027fedf4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(88);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0280ac24(storage, a);
    *(const void**)((char*)storage + 12) = &data_1013a118;
    void* member = (char*)storage + 80;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

extern "C" void fn_0280ad8c(void* object, unsigned flags);

extern "C" void fn_027fee88(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0280ad8c, 0, 0>(object, release_flags);
}

typedef int s32;

extern "C" void fn_0280b620(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_1013a0ec;

namespace {
struct Object {
    unsigned char padding_0[0x50];
    unsigned char member[1];
};

struct Registration {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_027ff0b8(void* object) {
    Registration registration;

    fn_0280b620(object);
    registration.second = &data_10263910;
    registration.first = &data_1013a0ec;
    fn_030e9aa8(object, ((Object*)object)->member, &registration.first);
}

extern "C" bool fn_027ff334(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027ff340(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027ff34c(void* p) { return false; }

extern "C" bool fn_027ff354(void* p) { return false; }

extern "C" bool fn_027ff35c(void* p) { return true; }

extern "C" bool fn_027ff364(void* p) { return false; }

extern "C" bool fn_027ff36c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_027ff384(const void* object) {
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

extern "C" void* fn_027ff38c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027ff3ac(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027ff3b4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }
