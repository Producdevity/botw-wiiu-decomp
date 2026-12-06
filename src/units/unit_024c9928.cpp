#include "botw/ghs_intrinsics.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_024c65cc(void* object, unsigned flags) {
    if (object) {
        unsigned char* bytes = static_cast<unsigned char*>(object);
        void* handle = bytes + 0x10;
        fn_0378da14(handle);
        fn_0378da14(bytes + 4);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" int fn_025e7548(void*);

extern "C" void fn_02b7f998(float*, void*);

namespace {
struct Object {
    void* owner;
    char unknown_4[0x174 - 4];
    float vector[1];
};
} // namespace

extern "C" int fn_024c695c(void** object) {
    Object* self = (Object*)object;
    if (fn_025e7548(self) == 0) {
        return 0;
    }
    fn_02b7f998(self->vector, self->owner);
    return 1;
}

extern "C" void fn_024c7c68(void* object);

extern "C" void fn_025e83d8(void* object);

extern "C" void fn_024c8880(void* object) {
    __schedule_barrier();
    fn_024c7c68(object);
    fn_025e83d8(object);
}

extern "C" unsigned char data_100c87a8[];

extern "C" unsigned char data_100c87bc[];

extern "C" unsigned char data_100c87d0[];

extern "C" unsigned char data_100c87e0[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_025e83dc(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_030ea284(void*, void*, void*);

struct Fn024c88b4Self {
    unsigned char unknown_0[304];
    void* params[4];
};

extern "C" void fn_024c88b4(Fn024c88b4Self* self) {
    SafeString key;
    SafeString* k = &key;
    fn_025e83dc(self);
    key.vtable = &data_10263910;
    key.string = (const char*)data_100c87a8;
    if (true) {
        fn_030e9be0(self, &self->params[0], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100c87bc;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100c87d0;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100c87e0;
    }
    fn_030ea284(self, &self->params[3], k);
}

extern "C" bool fn_024c9cb8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024c9cc4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024c9cd0(void* p) { return false; }

extern "C" bool fn_024c9cd8(void* p) { return false; }

extern "C" bool fn_024c9ce0(void* p) { return true; }

extern "C" bool fn_024c9ce8(void* p) { return false; }

extern "C" bool fn_024c9cf0(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_024c9d08(const void* object) {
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

extern "C" void* fn_024c9d10(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_024c9d30(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024c9d38(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned value;
};
} // namespace

extern "C" void* fn_024c9e3c(void* storage) {
    if (!storage) {
        storage = fn_0308e578(sizeof(Storage));
        if (!storage)
            return storage;
    }
    static_cast<Storage*>(storage)->value = 0;
    return storage;
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b208, data_1048b204, data_100c85fc, Pointer,
                            data_104892c8, data_1048b1fc, data_100c85dc, Pointer, data_10485ed8,
                            data_10486e88, data_100c85cc, Pointer, data_10485ed0, data_10486d38,
                            data_100c85bc);

extern "C" bool fn_024c9e78(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
