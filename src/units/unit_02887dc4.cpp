#include "botw/teardown.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02884b3c(void*, const void*);

extern "C" unsigned char data_1014dc44[];

extern "C" void* fn_02887c5c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(700);
        if (!storage)
            return storage;
    }
    fn_02884b3c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1014dc44;
    return storage;
}

extern "C" void fn_02884ba0(void* object, unsigned flags);

extern "C" void fn_02887cc0(void* object, unsigned flags) {
    teardown::destroy<fn_02884ba0, 0, 0>(object, flags);
}

extern "C" bool fn_02887e18(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02887e24(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02887e30(void*) { return false; }

extern "C" bool fn_02887e38(void*) { return false; }

extern "C" bool fn_02887e40(void* p) { return true; }

extern "C" bool fn_02887e48(void* p) { return false; }

extern "C" bool fn_02887e50(void*) { return true; }

extern "C" void fn_02887e58(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02887e68(const void* object) {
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

extern "C" void* fn_02887e70(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02887e90(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02887e98(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" int fn_02887ea4(void* p) { return 9; }

extern "C" bool fn_02887eac(void* p) { return false; }

extern "C" bool fn_02887eb8(void* p) { return false; }
