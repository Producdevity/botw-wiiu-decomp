#include "botw/teardown.h"

extern "C" void fn_037fd130(void*, void*);

extern "C" char* data_1047c3d8;

namespace {
struct ResourceReleaseTarget {
    char unknown_0[0x14C];
    void* resource;
};
} // namespace

extern "C" void fn_034d3fa8(void* object) {
    ResourceReleaseTarget* self;
    void* resource;

    self = static_cast<ResourceReleaseTarget*>(object);
    resource = self->resource;
    if (resource != 0) {
        fn_037fd130(data_1047c3d8, resource);
        self->resource = 0;
    }
}

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct ZeroedWord {
    unsigned value;
};
} // namespace

extern "C" void* fn_034d6b90(void* storage) {
    if (!storage) {
        storage = fn_0308e578(sizeof(ZeroedWord));
        if (!storage)
            return storage;
    }
    static_cast<ZeroedWord*>(storage)->value = 0;
    return storage;
}

extern "C" void fn_0434ac60(int, int);

extern "C" void fn_034d6bcc(void* object) {
    fn_0434ac60(*(int*)((char*)object + 36), *(int*)((char*)object + 40));
}

extern "C" void fn_034d8e20(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_034d93c8(void* storage) {
    if (!storage) {
        storage = fn_0308e578(sizeof(ZeroedWord));
        if (!storage)
            return storage;
    }
    static_cast<ZeroedWord*>(storage)->value = 0;
    return storage;
}

extern "C" void fn_034d9404(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e5a0(unsigned size, void* heap, int alignment);

extern "C" void* fn_034d98f8(void*, void*);

extern "C" void fn_0406f4b8(int, void*);

namespace {
struct Source {
    char unknown_0[92];
    int id;
};
} // namespace

extern "C" void* fn_034d9950(void* heap, void* source) {
    void* object = fn_0308e5a0(0xCU, heap, 4);

    if (object != 0) {
        object = fn_034d98f8(object, source);
    }
    fn_0406f4b8(((Source*)source)->id, object);
    return object;
}

typedef int s32;

extern "C" void* fn_0308e578(unsigned);

extern "C" s32 data_102cda98;

namespace {
struct VtableHolder {
    s32* vtable;
    s32 value;
};
} // namespace

extern "C" void fn_034d9c98(void* storage, s32 value) {
    VtableHolder* object = (VtableHolder*)storage;
    if (object != 0 || (object = (VtableHolder*)fn_0308e578(8U), object != 0)) {
        object->value = value;
        object->vtable = &data_102cda98;
    }
}

extern "C" void fn_034da0f4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_034da108(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_034da11c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_034da75c(int, void*, int);

extern "C" void fn_034da880(int value, void* object, void* other) {
    *(int*)object = *(int*)((char*)other + 28);
    fn_034da75c(value, object, *(int*)other);
}

extern "C" int (*data_102630ec)(int);

extern "C" int fn_034db31c(void* self, unsigned int type) {
    int mask = 1;
    if (type == 0x10000 && (data_102630ec(*(int*)((char*)self + 8)) & mask)) {
        return 1;
    }
    return 0;
}

extern "C" unsigned data_10555390;

extern "C" float data_10555394;

extern "C" float data_10555398;

extern "C" unsigned data_1055539c;

extern "C" const float data_102cdbb0;

extern "C" const float data_102cdbb4;

extern "C" void fn_034db378() {
    data_10555390 = 0;
    data_10555394 = data_102cdbb0;
    data_10555398 = data_102cdbb4;
    data_1055539c = 0x8004efu;
}
