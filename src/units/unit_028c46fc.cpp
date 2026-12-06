#include "botw/ghs_intrinsics.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_028c36c0(void* context);

extern "C" void fn_028cb23c(void* context);

extern "C" void fn_028c3bac(void* context) {
    __schedule_barrier();
    fn_028c36c0(context);
    fn_028cb23c(context);
}

typedef float f32;

extern "C" int fn_028c3f04(void*, void*);

extern "C" void fn_028ccd7c(void*, float*);

extern "C" void fn_028c442c(void* object, f32* other) {
    if (fn_028c3f04(object, other) == 0) {
        fn_028ccd7c(object, other);
    }
}

extern "C" bool fn_028c4924(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_028c4968(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_028c4b50(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028c4b5c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028c4b68(void* p) { return false; }

extern "C" bool fn_028c4b70(void* p) { return false; }

extern "C" bool fn_028c4b78(void* p) { return true; }

extern "C" bool fn_028c4b80(void* p) { return false; }

extern "C" bool fn_028c4b88(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_028c4ec0(const void* object) {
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

extern "C" void* fn_028c4ec8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028c4ee8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028c4ef0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048daa8, data_1048daac, data_10157d54, Pointer,
                            data_1048daa0, data_1048daa4, data_10157cf4, Pointer, data_10485ed8,
                            data_10486e88, data_10157ce4, Pointer, data_10485ed0, data_10486d38,
                            data_10157cd4);

extern "C" bool fn_028c4f08(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
