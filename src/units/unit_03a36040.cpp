#include "botw/teardown.h"

extern "C" void fn_03c485a0(void* object, unsigned flags);

extern "C" void fn_03a32fbc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03c485a0, 0, 0>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned);

extern "C" void fn_03c48004(void*, void*, void*, void*);

extern "C" unsigned char data_1035c894[];

namespace {
struct VtableAssignTarget {
    unsigned char unknown_0[8];
    unsigned char* vtable;
};
} // namespace

extern "C" void* fn_03a34054(void* memory, void* first, void* second, void* third) {
    VtableAssignTarget* self = static_cast<VtableAssignTarget*>(memory);
    if (self == 0) {
        self = static_cast<VtableAssignTarget*>(fn_0308e578(0xB0));
    }
    if (self != 0) {
        fn_03c48004(self, first, second, third);
        self->vtable = data_1035c894;
    }
    return self;
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_03c48088(void*, const void*);

extern "C" void* fn_03a340d8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(176);
        if (!storage)
            return storage;
    }
    fn_03c48088(storage, arg);
    *(const void**)((char*)storage + 8) = data_1035c894;
    return storage;
}

extern "C" void fn_03c480fc(void* object, unsigned flags);

extern "C" void fn_03a341b8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03c480fc, 0, 0>(object, release_flags);
}

extern "C" void fn_03c48290(void*, void*, void*, void*);

extern "C" unsigned char data_1035c944[];

extern "C" void* fn_03a3420c(void* memory, void* first, void* second, void* third) {
    VtableAssignTarget* self = static_cast<VtableAssignTarget*>(memory);
    if (self == 0) {
        self = static_cast<VtableAssignTarget*>(fn_0308e578(0xC0));
    }
    if (self != 0) {
        fn_03c48290(self, first, second, third);
        self->vtable = data_1035c944;
    }
    return self;
}

// TYPE-UNRESOLVED size

extern "C" void* fn_03c48464(void*, const void*);

extern "C" void* fn_03a34290(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(192);
        if (!storage)
            return storage;
    }
    fn_03c48464(storage, arg);
    *(const void**)((char*)storage + 8) = data_1035c944;
    return storage;
}

extern "C" void fn_03a34370(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03c485a0, 0, 0>(object, release_flags);
}

extern "C" void fn_03c49a34(void* object, unsigned flags);

extern "C" void fn_03a344b4(void* object, unsigned flags) {
    teardown::destroy<fn_03c49a34, 0, 0>(object, flags);
}

extern "C" void fn_03c4bdc4(void* object, unsigned flags);

extern "C" void fn_03a349b4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03c4bdc4, 0, 0>(object, release_flags);
}

extern "C" unsigned char data_1035cbec[];

extern "C" void fn_03c4952c(void*, int, int);

namespace {
struct Instance {
    char unknown_0[8];
    const void* table;
};
} // namespace

extern "C" void* fn_03a34a08(void* object, int param1, int param2) {
    Instance* instance;

    instance = (Instance*)object;
    if (instance == 0) {
        instance = (Instance*)fn_0308e578(0xA4U);
    }
    if (instance != 0) {
        fn_03c4952c(instance, param1, param2);
        const void* vtable = data_1035cbec;
        instance->table = vtable;
    }
    return instance;
}

extern "C" void* fn_03c49888(void*, const void*);

extern "C" void* fn_03a34a7c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(164);
        if (!storage)
            return storage;
    }
    fn_03c49888(storage, arg);
    *(const void**)((char*)storage + 8) = data_1035cbec;
    return storage;
}

extern "C" void fn_03a34e24(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03c49a34, 0, 0>(object, release_flags);
}

extern "C" void fn_03a353a0() {}
