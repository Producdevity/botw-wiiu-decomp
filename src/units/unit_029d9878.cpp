#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_10182094[];

extern "C" void* fn_029d9674(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = data_10182094;
    *(unsigned*)((char*)storage + 20) = 0;
    *(unsigned*)((char*)storage + 24) = 0;
    return storage;
}

extern "C" void fn_029d96e4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029d96f8(void* p) { return true; }

typedef unsigned char u8;

typedef int s32;

extern "C" void fn_034c44a4(void*, int);

namespace {
struct Component {
    unsigned char unknown_0[0xD0];
    s32 first;
    s32 second;
};

struct Owner {
    unsigned char unknown_0[0x3A0];
    Component* component;
};

struct OwnerEnableContext {
    Owner* owner;
    unsigned char unknown_4[0x14];
    u8* enabled;
};
} // namespace

extern "C" void fn_029d97a8(void* object_ptr) {
    OwnerEnableContext* object = static_cast<OwnerEnableContext*>(object_ptr);
    if (*object->enabled != 0) {
        Component* component = object->owner->component;
        if (component != 0) {
            fn_034c44a4(component, component->first);
            fn_034c44a4(component, component->second);
        }
    }
}

extern "C" unsigned char data_10182074[];

extern "C" unsigned char data_1018207c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ff774(void*, void*, void*);

extern "C" void fn_030ff810(void*, void*, const SafeString*);

extern "C" void fn_029d9804(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10182074;
        fn_030ff774(self, (char*)self + 20, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1018207c;
    }
    fn_030ff810(self, (char*)self + 24, &key);
}

extern "C" unsigned data_104fa308;

extern "C" float data_104fa30c;

extern "C" float data_104fa310;

extern "C" unsigned data_104fa314;

extern "C" const float data_1018208c;

extern "C" const float data_10182090;

extern "C" void fn_029d9878() {
    data_104fa308 = 0;
    data_104fa30c = data_1018208c;
    data_104fa310 = data_10182090;
    data_104fa314 = 0x8004efu;
}
