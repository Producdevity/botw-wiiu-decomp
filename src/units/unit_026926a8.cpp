#include "botw/ghs_intrinsics.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_037b7d90(void*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0378da14((char*)object + 0x8C);
        fn_037b7d90(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_0268fa1c(void* object, unsigned flags) { destroy(object, flags); }

typedef signed char s8;

typedef int s32;

typedef unsigned int u32;

extern "C" s32 fn_0268fa78(void* arg0) {
    s32 var_r8;
    s8* temp_r9;

    var_r8 = 0;
loop_1:
    temp_r9 = (s8*)((char*)arg0 + 0x84 + var_r8);
    var_r8 += 1;
    *temp_r9 = 0;
    if (var_r8 < 3) {
    loop_3:
        if ((u32)var_r8 >= 3U) {
            var_r8 += 1;
            (*(s8*)((char*)(arg0) + (0x84))) = 0;
            if (var_r8 < 3) {
                goto loop_3;
            }
        } else {
            goto loop_1;
        }
    }
    return 1;
}

extern "C" void fn_025a1ce8(void* object, void* context);

struct Opaque_0268fabc {
    unsigned char unknown_00[0x88];
    int index;
    unsigned char handle[4];
};

extern "C" void fn_0268fabc(Opaque_0268fabc* self, void* context) {
    self->index = -1;
    fn_0378da14(self->handle);
    fn_025a1ce8(self, context);
}

extern "C" void fn_0268fb0c(void*, int);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" s32 data_1010ab5c;

extern "C" void fn_0268fc60(void* object) {
    fn_0268fb0c(object, 1);
    fn_037b8284(object, &data_1010ab5c, 0);
}

extern "C" bool fn_026928d4(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02692a48(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02692a54(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02692a60(void* p) { return false; }

extern "C" bool fn_02692a68(void* p) { return false; }

extern "C" bool fn_02692a70(void* p) { return true; }

extern "C" bool fn_02692a78(void* p) { return false; }

extern "C" bool fn_02692a80(void* p) { return false; }

extern "C" bool fn_02692a88(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02692bec(const void* object) {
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

extern "C" void* fn_02692bf4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02692c14(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02692c1c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c4d0, data_1048c4d4, data_1010aad4, Pointer,
                            data_1048b1d4, data_1048b1d8, data_1010aac4, Pointer, data_10485ed8,
                            data_10486e88, data_1010aab4, Pointer, data_10485ed0, data_10486d38,
                            data_1010aaa4);

extern "C" bool fn_02692c28(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
