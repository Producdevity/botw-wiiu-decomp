#include "botw/teardown.h"

extern "C" bool fn_02a993c4(void* p) { return false; }

extern "C" bool fn_02a993cc(void* p) { return false; }

extern "C" bool fn_02a993d4(void* p) { return true; }

extern "C" bool fn_02a993dc(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02a993e8(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_1019d674[];

extern "C" void* fn_02a99428(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0314b124(storage, arg);
    *(const void**)((char*)storage + 12) = data_1019d674;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a9948c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02a99518(void* p) { return false; }

extern "C" bool fn_02a99520(void* p) { return false; }

extern "C" bool fn_02a99528(void* p) { return true; }

extern "C" bool fn_02a99538(void* p) { return true; }

extern "C" unsigned char data_1019d8e0[];

extern "C" void* fn_02a99544(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0314b124(storage, arg);
    *(const void**)((char*)storage + 12) = data_1019d8e0;
    return storage;
}

extern "C" void fn_02a995a8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

typedef int s32;

typedef unsigned int u32;

namespace {
struct OwnerVtable {
    void* padding_0[195];
    void* (*getInfo)(void*);
};

struct Owner {
    unsigned char padding_0[0xE8];
    const OwnerVtable* vtable;
};

struct Info {
    unsigned char padding_0[8];
    u32 flags;
};
} // namespace

extern "C" s32 fn_02a995fc(void** object_slot) {
    Owner* owner = (Owner*)*object_slot;
    Info* info = (Info*)owner->vtable->getInfo(owner);
    if ((info != 0) && ((info->flags >> 0x16U) & 1)) {
        return 1;
    }
    return 0;
}
