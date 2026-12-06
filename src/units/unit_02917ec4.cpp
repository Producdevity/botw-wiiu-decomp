#include "botw/teardown.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02919844(void*, const void*);

extern "C" unsigned char data_1016451c[];

extern "C" void* fn_02917d80(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02919844(storage, a);
    *(const void**)((char*)storage + 12) = data_1016451c;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_029198b0(void* object, unsigned flags);

extern "C" void fn_02917dec(void* object, unsigned flags) {
    teardown::destroy<fn_029198b0, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_02919b40(void*);

extern "C" void fn_030e9c7c(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10164508;

namespace {
struct Object {
    unsigned char unknown_0[0x24];
    unsigned char member[1];
};

struct Registration {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_02917e50(void* object) {
    Registration registration;

    fn_02919b40(object);
    registration.second = &data_10263910;
    registration.first = &data_10164508;
    fn_030e9c7c(object, ((Object*)object)->member, &registration.first);
}

extern "C" void fn_02917ea4(void* p, float* out) {
    const char* q = *(const char* const*)((const char*)p + 36);
    out[0] = *(const float*)(q + 0);
    out[1] = *(const float*)(q + 4);
    out[2] = *(const float*)(q + 8);
}

extern "C" unsigned data_104f0fec;

extern "C" float data_104f0ff0;

extern "C" float data_104f0ff4;

extern "C" unsigned data_104f0ff8;

extern "C" const float data_10164514;

extern "C" const float data_10164518;

extern "C" void fn_02917ec4() {
    data_104f0fec = 0;
    data_104f0ff0 = data_10164514;
    data_104f0ff4 = data_10164518;
    data_104f0ff8 = 0x8004efu;
}

extern "C" bool fn_02917f04(void*) { return false; }

extern "C" bool fn_02917f0c(void*) { return false; }

extern "C" bool fn_02917f14(void* p) { return true; }

extern "C" bool fn_02917f1c(void* p) { return false; }

extern "C" bool fn_02917f24(void* p) { return false; }

extern "C" bool fn_02917f2c(void*) { return true; }

extern "C" void fn_02917f34(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02917f44(const void* object) {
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

extern "C" void* fn_02917f4c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02917f6c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02917f74(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02917f80(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_02917fbc(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048de14, data_1048de18, data_101644f8, Pointer,
                            data_1048cf60, data_1048cf5c, data_101644e8, Pointer, data_10485ed8,
                            data_10486e88, data_101644d8, Pointer, data_10485ed0, data_10486d38,
                            data_101644c8);

extern "C" bool fn_02917ff8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
