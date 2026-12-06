#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02913b88(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_029128b4(void*, const void*);

extern "C" unsigned char data_10163118[];

extern "C" const float data_10163090;

extern "C" void* fn_02913bdc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(44);
        if (!storage)
            return storage;
    }
    fn_029128b4(storage, arg);
    *(const void**)((char*)storage + 12) = data_10163118;
    *(unsigned*)((char*)storage + 32) = 0;
    *(float*)((char*)storage + 36) = data_10163090;
    *(unsigned char*)((char*)storage + 40) = 0;
    *(unsigned char*)((char*)storage + 41) = 0;
    return storage;
}

extern "C" void fn_02912918(void* object, unsigned flags);

extern "C" void fn_02913c5c(void* object, unsigned flags) {
    teardown::destroy<fn_02912918, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_02912b28(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_101630a4;

namespace {
struct Fn02913f48Self {
    char unknown_0[0x20];
    char member_20[1];
};

struct Fn02913f48Self2 {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_02913f48(void* object) {
    Fn02913f48Self2 pair;

    fn_02912b28(object);
    pair.second = &data_10263910;
    pair.first = &data_101630a4;
    fn_030e9be0(object, static_cast<Fn02913f48Self*>(object)->member_20, &pair.first);
}

extern "C" unsigned data_104f0ed8;

extern "C" float data_104f0edc;

extern "C" float data_104f0ee0;

extern "C" unsigned data_104f0ee4;

extern "C" const float data_10163110;

extern "C" const float data_10163114;

extern "C" void fn_0291422c() {
    data_104f0ed8 = 0;
    data_104f0edc = data_10163110;
    data_104f0ee0 = data_10163114;
    data_104f0ee4 = 0x8004efu;
}

extern "C" bool fn_0291426c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02914278(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02914284(void* p) { return false; }

extern "C" bool fn_0291428c(void* p) { return false; }

extern "C" bool fn_02914294(void* p) { return true; }

extern "C" bool fn_0291429c(void* p) { return false; }

extern "C" bool fn_029142a4(void* p) { return false; }

extern "C" bool fn_029142ac(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_029142c4(const void* object) {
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

extern "C" void* fn_029142cc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_029142ec(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_029142f4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048dd8c, data_1048dd90, data_10163080, Pointer,
                            data_1048dd74, data_1048dd78, data_10163070, Pointer, data_10485ed8,
                            data_10486e88, data_10163060, Pointer, data_10485ed0, data_10486d38,
                            data_10163050);

extern "C" bool fn_02914304(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
