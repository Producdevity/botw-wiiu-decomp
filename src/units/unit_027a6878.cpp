#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_1012f5a8[];

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_027b80bc(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_027a5f74(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(428);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_027b80bc(storage, a);
    *(const void**)((char*)storage + 12) = data_1012f5a8;
    void* member = (char*)storage + 416;
    if (!member)
        member = fn_0308e578(8);
    if (member) {
        int offset = 0;
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + offset) = data_10263a00;
    }
    *(unsigned char*)((char*)storage + 424) = 0;
    return storage;
}

extern "C" void fn_027b8364(void* object, unsigned flags);

extern "C" void fn_027a6010(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_027b8364, 0, 0>(object, release_flags);
}

typedef int s32;

extern "C" void fn_027bdaac(void*);

extern "C" void fn_030e9fac(void*, void*, void*);

extern "C" s32 data_1012f550;

namespace {
struct Object {
    unsigned char unknown_0[0x1A0];
    unsigned char member[1];
};

struct Registration {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_027a6768(void* object) {
    Registration registration;

    fn_027bdaac(object);
    registration.second = &data_10263910;
    registration.first = &data_1012f550;
    fn_030e9fac(object, ((Object*)object)->member, &registration.first);
}

extern "C" unsigned data_104e4d94;

extern "C" float data_104e4d98;

extern "C" float data_104e4d9c;

extern "C" unsigned data_104e4da0;

extern "C" const float data_1012f5a0;

extern "C" const float data_1012f5a4;

extern "C" void fn_027a6878() {
    data_104e4d94 = 0;
    data_104e4d98 = data_1012f5a0;
    data_104e4d9c = data_1012f5a4;
    data_104e4da0 = 0x8004efu;
}

extern "C" bool fn_027a68b8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027a68c4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027a68d0(void* p) { return false; }

extern "C" bool fn_027a68d8(void* p) { return true; }

extern "C" bool fn_027a68e0(void* p) { return false; }

extern "C" bool fn_027a68e8(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_027a68fc(const void* object) {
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

extern "C" void* fn_027a6904(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027a6924(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027a692c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048ce6c, data_1048ce68, data_1012f4a4, Pointer,
                            data_1048b4f8, data_1048b4fc, data_1012f474, Pointer, data_10485ed8,
                            data_10486e88, data_1012f464, Pointer, data_10485ed0, data_10486d38,
                            data_1012f454);

extern "C" bool fn_027a6938(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
