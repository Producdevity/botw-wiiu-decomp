#include "botw/teardown.h"

extern "C" bool fn_029cf1d0(void* p) { return false; }

extern "C" bool fn_029cf1d8(void* p) { return false; }

extern "C" bool fn_029cf1e0(void* p) { return true; }

extern "C" bool fn_029cf1ec(void* p) { return true; }

extern "C" void fn_029cf1f8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int data_1017f644;

extern "C" float data_1017f628;

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_029cf210(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(48);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = &data_1017f644;
    *(unsigned*)((char*)storage + 20) = 0;
    *(float*)((char*)storage + 24) = data_1017f628;
    if (!((char*)storage + 28))
        fn_0308e578(12);
    *(unsigned*)((char*)storage + 40) = 1;
    *(unsigned char*)((char*)storage + 44) = 1;
    return storage;
}

extern "C" void fn_029cf2a4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029cf2b8(void* p) { return true; }

extern "C" void fn_03b9fe0c(void*, int, float);

namespace {
struct Manager {
    char unknown_0[0x40];
    void* first;
    void* second;
};

struct Owner {
    char unknown_0[0x398];
    Manager* manager;
};

struct OwnerFloatContext {
    Owner* owner;
    char unknown_4[0x14];
    float value;
};
} // namespace

extern "C" void fn_029cf2c0(void* object) {
    Owner* owner = static_cast<OwnerFloatContext*>(object)->owner;
    Manager* manager = owner->manager;
    fn_03b9fe0c(manager->second, 0x1F, static_cast<OwnerFloatContext*>(object)->value);
    owner = static_cast<OwnerFloatContext*>(object)->owner;
    manager = owner->manager;
    fn_03b9fe0c(manager->first, 0x1F, static_cast<OwnerFloatContext*>(object)->value);
}

extern "C" unsigned data_104f91a4;

extern "C" float data_104f91a8;

extern "C" float data_104f91ac;

extern "C" unsigned data_104f91b0;

extern "C" const float data_1017f63c;

extern "C" const float data_1017f640;

extern "C" void fn_029cf690() {
    data_104f91a4 = 0;
    data_104f91a8 = data_1017f63c;
    data_104f91ac = data_1017f640;
    data_104f91b0 = 0x8004efu;
}
