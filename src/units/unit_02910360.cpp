#include "botw/teardown.h"
#include "botw/descriptor_predicate.h"
#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_101623bc;

extern "C" float data_101622d8;

extern "C" void* fn_025918dc(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0290f224(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(216);
        if (!storage)
            return storage;
    }
    fn_025918dc(storage, arg);
    *(const void**)((char*)storage + 12) = &data_101623bc;
    void* member = (char*)storage + 188;
    if (!member)
        member = fn_0308e578(24);
    if (member) {
        *(unsigned*)((char*)member + 0) = 0;
        *(unsigned*)((char*)member + 8) = 0;
        *(unsigned*)((char*)member + 12) = 0;
        *(unsigned*)((char*)member + 16) = 0;
        *(unsigned*)((char*)member + 20) = 0;
    }
    *(float*)((char*)storage + 212) = data_101622d8;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0290f2c4(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

typedef int s32;

extern "C" int fn_0290f37c(int);

extern "C" int fn_0290fe58(void*);

extern "C" void fn_0290ffac(void*);

extern "C" void fn_0291005c(void*);

extern "C" s32 fn_02910118(void* object) {
    if (fn_0290fe58(object) != 0) {
        fn_0290ffac(object);
        return 1;
    }
    if (fn_0290f37c((s32)object) != 0) {
        fn_0291005c(object);
        return 1;
    }
    return 0;
}

extern "C" s32 fn_0291019c(void* object) {
    if (fn_0290fe58(object) != 0) {
        fn_0290ffac(object);
        return 1;
    }
    if (fn_0290f37c((s32)object) != 0) {
        fn_0291005c(object);
        return 1;
    }
    return 0;
}

extern "C" s32 fn_029102dc(void* object) {
    if (fn_0290fe58(object) != 0) {
        fn_0290ffac(object);
        return 1;
    }
    if (fn_0290f37c((s32)object) != 0) {
        fn_0291005c(object);
        return 1;
    }
    return 0;
}

extern "C" bool fn_02910694(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_029106a0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_029106ac(void* p) { return false; }

extern "C" bool fn_029106b4(void* p) { return false; }

extern "C" bool fn_029106bc(void* p) { return true; }

extern "C" bool fn_029106c4(void* p) { return false; }

extern "C" bool fn_029106cc(void* p) { return false; }

extern "C" bool fn_029106d4(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_029106ec(const void* object) {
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

extern "C" void* fn_029106f4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02910714(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0291071c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" char data_10162280[];

extern "C" char data_10263910[];

extern "C" bool fn_02910728(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_10162280;
    return fn_037b82e8(receiver, &descriptor);
}

extern "C" bool fn_02910764(void* p) { return true; }

extern "C" bool fn_0291076c(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048dd60, data_1048dd5c, data_101622c8, Pointer,
                            data_1048b5e0, data_1048b5e4, data_101622a8, Pointer, data_10485ed8,
                            data_10486e88, data_10162298, Pointer, data_10485ed0, data_10486d38,
                            data_10162288);

extern "C" bool fn_02910774(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
