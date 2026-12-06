#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0275f9c8(void* object);

extern "C" void fn_0327ac28(void* object);

extern "C" void fn_0327b808(void* object, void* other);

namespace {
struct Object {
    char unknown_0[0xA8];
    unsigned char flag;
};
} // namespace

extern "C" void fn_0275fe38(void* object, void* other) {
    fn_0275f9c8(object);
    if (((Object*)object)->flag != 0) {
        fn_0327ac28(object);
        ((Object*)object)->flag = 0;
        return;
    }
    fn_0327b808(object, other);
}

extern "C" void fn_02760590(void* context);

extern "C" void fn_0327d844(void* context);

extern "C" void fn_027605bc(void* context) {
    __schedule_barrier();
    fn_02760590(context);
    fn_0327d844(context);
}

extern "C" bool fn_027609c8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027609d4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027609e0(void* p) { return false; }

extern "C" bool fn_027609e8(void* p) { return false; }

extern "C" bool fn_027609f0(void* p) { return true; }

extern "C" bool fn_027609f8(void* p) { return false; }

extern "C" bool fn_02760a00(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02760a18(const void* object) {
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

extern "C" void* fn_02760a20(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02760a40(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02760a48(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02760a54(const unsigned char*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048cc10, data_1048cc14, data_101269b0, Pointer,
                            data_1048b520, data_1048b524, data_10126970, Pointer, data_10485ed8,
                            data_10486e88, data_10126960, Pointer, data_10485ed0, data_10486d38,
                            data_10126950);

extern "C" bool fn_02760ae8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
