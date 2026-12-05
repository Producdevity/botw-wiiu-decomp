#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_027b80bc(void*, const void*);

extern "C" unsigned char data_1012ee20[];

extern "C" void* fn_027a0a0c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(416);
        if (!storage)
            return storage;
    }
    fn_027b80bc(storage, arg);
    *(const void**)((char*)storage + 12) = data_1012ee20;
    return storage;
}

extern "C" void fn_027b8364(void* object, unsigned flags);

extern "C" void fn_027a0a70(void* object, unsigned flags) {
    teardown::destroy<fn_027b8364, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_027b8bcc(void*);

extern "C" void fn_037b8798(void*, void*, int, int, void*);

extern "C" s32 data_1012edf4;

extern "C" void fn_027a0ac8(void* object) {
    fn_027b8bcc(object);
    fn_037b8798(object, &data_1012edf4, 1, 3, 0);
}

extern "C" unsigned data_104e4d60;

extern "C" float data_104e4d64;

extern "C" float data_104e4d68;

extern "C" unsigned data_104e4d6c;

extern "C" const float data_1012ee18;

extern "C" const float data_1012ee1c;

extern "C" void fn_027a0b1c() {
    data_104e4d60 = 0;
    data_104e4d64 = data_1012ee18;
    data_104e4d68 = data_1012ee1c;
    data_104e4d6c = 0x8004efu;
}

extern "C" bool fn_027a0b5c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027a0b68(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027a0b74(void*) { return false; }

extern "C" bool fn_027a0b7c(void* p) { return true; }

extern "C" bool fn_027a0b84(void* p) { return false; }

extern "C" bool fn_027a0b8c(void*) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_027a0ba0(const void* object) {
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

extern "C" void* fn_027a0ba8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027a0bc8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027a0bd0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_027a0bdc(void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048ce50, data_1048ce54, data_1012ede4, Pointer,
                            data_1048b4f8, data_1048b4fc, data_1012edd4, Pointer, data_10485ed8,
                            data_10486e88, data_1012edc4, Pointer, data_10485ed0, data_10486d38,
                            data_1012edb4);

extern "C" bool fn_027a0be4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
