#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_026d5ad8(void*, const void*);

extern "C" unsigned char data_1015f8b0[];

extern "C" void* fn_02900eec(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(108);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_026d5ad8(storage, a);
    *(const void**)((char*)storage + 12) = data_1015f8b0;
    *(unsigned*)((char*)storage + 100) = 0;
    *(unsigned char*)((char*)storage + 104) = 0;
    return storage;
}

extern "C" void fn_026d5b90(void* object, unsigned flags);

extern "C" void fn_02900f5c(void* object, unsigned flags) {
    teardown::destroy<fn_026d5b90, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_026d5ddc(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1015f860;

namespace {
struct Object {
    unsigned char padding_0[0x64];
    unsigned char member[1];
};

struct Registration {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_029010b0(void* object) {
    Registration registration;

    fn_026d5ddc(object);
    registration.second = &data_10263910;
    registration.first = &data_1015f860;
    fn_030e9b44(object, ((Object*)object)->member, &registration.first);
}

extern "C" bool fn_02901350(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0290135c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02901368(void*) { return false; }

extern "C" bool fn_02901370(void*) { return false; }

extern "C" bool fn_02901378(void* p) { return true; }

extern "C" bool fn_02901380(void* p) { return false; }

extern "C" bool fn_02901388(void*) { return true; }

extern "C" void fn_02901390(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_029013a0(const void* object) {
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

extern "C" void* fn_029013a8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_029013c8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_029013d0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_029013dc(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048dcbc, data_1048dcc0, data_1015f828, Pointer,
                            data_1048c708, data_1048c70c, data_1015f818, Pointer, data_1048c700,
                            data_1048c704, data_1015f808, Token, data_10485ed8, data_10486e88,
                            data_1015f7f8, Token, data_10485ed0, data_10486d38, data_1015f7e8);

extern "C" bool fn_029013e4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
