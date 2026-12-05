#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02579030(void*, const void*);

extern "C" unsigned char data_100e29a0[];

extern "C" void* fn_0256de44(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(356);
        if (!storage)
            return storage;
    }
    fn_02579030(storage, arg);
    *(const void**)((char*)storage + 12) = data_100e29a0;
    return storage;
}

extern "C" void fn_0256dea8(void*);

extern "C" int fn_02b1c888(void*);

extern "C" void* data_10463c60;

extern "C" void fn_0256dee8(void* object) {
    if ((data_10463c60 != 0) && (fn_02b1c888(data_10463c60) == 1)) {
        fn_0256dea8(object);
    }
}

extern "C" void fn_0256dee8(void*);

extern "C" void fn_0257937c(void* object, unsigned flags);

extern "C" void fn_0308e6d0(void*);

namespace {
struct Object {
    unsigned char padding_0[12];
    const void* vtable;
};
} // namespace

extern "C" void fn_0256df34(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        static_cast<Object*>(object)->vtable = data_100e29a0;
        fn_0256dee8(object);
        fn_0257937c(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

typedef unsigned char u8;

typedef int s32;

extern "C" int fn_02e17694(void*);

extern "C" int fn_02e176a4(void*);

extern "C" u8 fn_0256df9c(void) {
    s32 first = fn_02e17694(0);
    s32 second = fn_02e176a4(0);
    s32 result = 0;
    if ((first != 0) && (second == 0)) {
        result = 1;
    }
    return result;
}

extern "C" void fn_0256dff0(void*);

extern "C" int fn_02579490(void*);

extern "C" s32 fn_0256e064(void* object) {
    if (fn_02579490(object) == 0) {
        return 0;
    }
    fn_0256dff0(object);
    return 1;
}

extern "C" void fn_025796c8(void* object);

extern "C" void fn_0256e300(void* object);

extern "C" void fn_0256e314(void* object) {
    __schedule_barrier();
    fn_025796c8(object);
    fn_0256e300(object);
}

extern "C" void fn_0256e618(int a0, int a1) {}

extern "C" bool fn_0256f35c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0256f368(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0256f374(void* p) { return false; }

extern "C" bool fn_0256f37c(void* p) { return false; }

extern "C" bool fn_0256f384(void* p) { return true; }

extern "C" bool fn_0256f38c(void* p) { return false; }

extern "C" bool fn_0256f394(void* p) { return true; }

extern "C" unsigned fn_0256f3ac(void* p) { return *(unsigned*)((char*)p + 24); }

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

extern "C" void* fn_0256f3b4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0256f3d4(void* p) { return false; }

extern "C" bool fn_0256f3e8(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048bac0, data_1048babc, data_100e2910, Pointer,
                            data_1048baa8, data_1048baac, data_100e2900, Pointer, data_1048b8dc,
                            data_1048b8d8, data_100e2890, Token, data_10485ed8, data_10486e88,
                            data_100e2880, Token, data_10485ed0, data_10486d38, data_100e2870);

extern "C" bool fn_0256f3f0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
