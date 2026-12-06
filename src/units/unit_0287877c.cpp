#include "botw/runtime_type_chain.h"

extern "C" void fn_02877314(void*);

extern "C" void fn_02878150(void*);

extern "C" void fn_02878408(void*);

extern "C" void fn_0327d5ac(void*);

extern "C" void fn_028785a8(void* object) {
    fn_0327d5ac(object);
    fn_02878150(object);
    fn_02877314(object);
    fn_02878408(object);
}

typedef int s32;

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" void fn_0327d848(void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1014ba40;

namespace {
struct Object {
    unsigned char unknown_0[0xA8];
    unsigned char member[1];
};

struct Registration {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_02878728(void* object) {
    Registration registration;

    fn_0327d848(object);
    registration.second = &data_10263910;
    registration.first = &data_1014ba40;
    fn_030ea284(object, ((Object*)object)->member, &registration.first);
}

extern "C" bool fn_028789f4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02878a00(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02878a0c(void* p) { return false; }

extern "C" bool fn_02878a14(void* p) { return false; }

extern "C" bool fn_02878a1c(void* p) { return true; }

extern "C" bool fn_02878a24(void* p) { return false; }

extern "C" bool fn_02878a2c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02878a44(const void* object) {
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
    unsigned char unknown_0[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_02878a4c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02878a6c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02878a74(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02878a80(const unsigned char*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d7f0, data_1048d7f4, data_1014b8d0, Pointer,
                            data_1048b520, data_1048b524, data_1014b890, Pointer, data_10485ed8,
                            data_10486e88, data_1014b880, Pointer, data_10485ed0, data_10486d38,
                            data_1014b870);

extern "C" bool fn_02878b24(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
