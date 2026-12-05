#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02bfbc24(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02bfabc0(void*, const void*);

extern "C" unsigned char data_101bd8c0[];

extern "C" unsigned char data_101bda20[];

extern "C" void* fn_02bfbc78(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02bfabc0(storage, a);
    *(const void**)((char*)storage + 12) = data_101bd8c0;
    *(const void**)((char*)storage + 36) = data_101bda20;
    return storage;
}

extern "C" unsigned data_1050f888;

extern "C" float data_1050f88c;

extern "C" float data_1050f890;

extern "C" unsigned data_1050f894;

extern "C" const float data_101bd8b8;

extern "C" const float data_101bd8bc;

extern "C" void fn_02bfbd38() {
    data_1050f888 = 0;
    data_1050f88c = data_101bd8b8;
    data_1050f890 = data_101bd8bc;
    data_1050f894 = 0x8004efu;
}

extern "C" bool fn_02bfbdf8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02bfbe04(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02bfbe10(void* p) { return false; }

extern "C" bool fn_02bfbe18(void* p) { return false; }

extern "C" bool fn_02bfbe20(void* p) { return true; }

extern "C" bool fn_02bfbe28(void* p) { return false; }

extern "C" bool fn_02bfbe30(void* p) { return false; }

extern "C" bool fn_02bfbe38(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02bfbe50(const void* object) {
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

extern "C" void* fn_02bfbe58(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02bfbe78(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02bfbe80(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1049016c, data_10490644, data_101bd8a8, Pointer,
                            data_10490160, data_10490638, data_101bd898, Pointer, data_10485ed8,
                            data_10486e88, data_101bd888, Pointer, data_10485ed0, data_10486d38,
                            data_101bd878);

extern "C" bool fn_02bfbe8c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
