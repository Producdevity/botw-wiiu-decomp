#include "botw/lookup_copy.h"
#include "botw/ghs_intrinsics.h"

extern "C" void* const data_100d01f4[];

extern "C" void* fn_024fb274(void* p, int index) { return data_100d01f4[index]; }

typedef signed char s8;

typedef int s32;

extern "C" int fn_0267301c(void*);

namespace {
struct Object {
    char unknown_0[0x3B8];
    s8 flag_3b8;
};
} // namespace

extern "C" s32 fn_024fb288(void* object) {
    if (fn_0267301c(object) == 0) {
        return 0;
    }
    ((Object*)object)->flag_3b8 = 0;
    return 1;
}

extern "C" bool fn_024fd7ac(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_024fd9b8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024fd9c4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024fd9d0(void* p) { return false; }

extern "C" bool fn_024fd9d8(void* p) { return false; }

extern "C" bool fn_024fd9e0(void* p) { return true; }

extern "C" bool fn_024fd9e8(void* p) { return false; }

extern "C" bool fn_024fd9f0(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_024fdca0(const void* object) {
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

extern "C" void* fn_024fdca8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_024fdcc8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024fdcd0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_024fdce0(void* p) { return (char*)p + 16; }

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0378da14(void* handle);

namespace {
inline void destroy(void* object, int flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0378da14((char*)object + 0x10);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_024fdce8(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_024fdd38(void* p) { return true; }
