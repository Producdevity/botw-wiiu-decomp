#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025c19fc(void*, const void*);

extern "C" unsigned char data_101626b0[];

extern "C" void* fn_02910870(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(680);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_025c19fc(storage, a);
    *(const void**)((char*)storage + 12) = data_101626b0;
    *(unsigned char*)((char*)storage + 676) = 0;
    return storage;
}

extern "C" void fn_025c21d0(void* object, unsigned flags);

extern "C" void fn_029108dc(void* object, unsigned flags) {
    teardown::destroy<fn_025c21d0, 0, 0>(object, flags);
}

extern "C" void* const data_101625a4[];

extern "C" void* fn_02910930(void* p, int index) { return data_101625a4[index]; }

extern "C" void fn_025c6a20(void* context);

extern "C" void fn_02910c0c(void* context);

extern "C" void fn_02910c54(void* context) {
    __schedule_barrier();
    fn_025c6a20(context);
    fn_02910c0c(context);
}

extern "C" bool fn_0291144c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02911458(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02911464(void*) { return false; }

extern "C" bool fn_0291146c(void*) { return false; }

extern "C" bool fn_02911474(void* p) { return true; }

extern "C" bool fn_0291147c(void* p) { return false; }

extern "C" bool fn_02911484(void*) { return true; }

extern "C" void fn_0291148c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0291149c(const void* object) {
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

extern "C" void* fn_029114a4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_029114c4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_029114cc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_029114d8(void* p) { return true; }

extern "C" bool fn_029114e0(void* p) { return false; }

extern "C" bool fn_029114ec(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048dd64, data_1048dd68, data_10162594, Pointer,
                            data_1048b490, data_1048b494, data_10162584, Pointer, data_10485ed8,
                            data_10486e88, data_10162574, Pointer, data_10485ed0, data_10486d38,
                            data_10162564);

extern "C" bool fn_029114f4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
