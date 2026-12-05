#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025c19fc(void*, const void*);

extern "C" unsigned char data_10102688[];

extern "C" void* fn_0265b4f8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(676);
        if (!storage)
            return storage;
    }
    fn_025c19fc(storage, arg);
    *(const void**)((char*)storage + 12) = data_10102688;
    return storage;
}

extern "C" void fn_025c21d0(void* object, unsigned flags);

extern "C" void fn_0265b55c(void* object, unsigned flags) {
    teardown::destroy<fn_025c21d0, 0, 0>(object, flags);
}

extern "C" void* fn_029573f4(void* object);

extern "C" void* fn_0265b5b8(void* object) { return fn_029573f4(*(char**)object); }

extern "C" void fn_0265b648(void* object);

extern "C" void fn_025c6c00(void* object);

extern "C" void fn_0265b800(void* object) {
    __schedule_barrier();
    fn_0265b648(object);
    fn_025c6c00(object);
}

extern "C" void* const data_101025d0[];

extern "C" void* fn_0265b860(void* p, int index) { return data_101025d0[index]; }

extern "C" void fn_0265b5c0(void* context);

extern "C" void fn_025c7b60(void** object);

extern "C" void fn_0265bae8(void** context) {
    __schedule_barrier();
    fn_0265b5c0(context);
    fn_025c7b60(context);
}

extern "C" void fn_025c7c54(void* context);

extern "C" void fn_0265bb1c(void* context) {
    __schedule_barrier();
    fn_0265b5c0(context);
    fn_025c7c54(context);
}

extern "C" bool fn_0265bd78(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0265bd84(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0265bd90(void*) { return false; }

extern "C" bool fn_0265bd98(void*) { return false; }

extern "C" bool fn_0265bda0(void* p) { return true; }

extern "C" bool fn_0265bda8(void* p) { return false; }

extern "C" bool fn_0265bdb0(void*) { return true; }

extern "C" void fn_0265bdb8(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0265bdc8(const void* object) {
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

extern "C" void* fn_0265bdd0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0265bdf0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0265bdf8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0265be04(void* p) { return true; }

extern "C" bool fn_0265be0c(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c268, data_1048c26c, data_10102590, Pointer,
                            data_1048b490, data_1048b494, data_10102570, Pointer, data_10485ed8,
                            data_10486e88, data_10102560, Pointer, data_10485ed0, data_10486d38,
                            data_10102550);

extern "C" bool fn_0265be14(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" int fn_0265bf10(void* p) { return 10; }
