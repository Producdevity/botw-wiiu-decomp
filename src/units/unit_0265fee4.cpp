#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_037b7d90(void*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0378da14((char*)object + 0xA8);
        fn_037b7d90(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_0265e7e4(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_0265e840(void* p) { return true; }

typedef int s32;

typedef float f32;

extern "C" void fn_02b3277c(void*, float);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" f32 data_10102f88;

extern "C" s32 data_10102f8c;

extern "C" void fn_0265ed34(void** object) {
    fn_02b3277c(*object, data_10102f88);
    fn_037b8284(object, &data_10102f8c, 0);
}

typedef unsigned char u8;

namespace {
struct Object {
    char unknown_0[0x9C];
    f32 value;
    char unknown_a0[8];
    char target[1];
};
} // namespace

extern "C" bool fn_0378dacc(void*, void*);

extern "C" f32 data_10102f9c;

extern "C" u8 fn_0265ed80(void* object, void* other) {
    s32 result = 0;
    if (fn_0378dacc(static_cast<Object*>(object)->target, other) != 0 &&
        static_cast<Object*>(object)->value > data_10102f9c) {
        result = 1;
    }
    return result;
}

namespace {
struct Actor {
    unsigned char unknown_0[0x364];
    int flags;
};
} // namespace

extern "C" f32 data_10103034;

extern "C" void fn_0265fc48(void** holder) {
    fn_02b3277c(*holder, data_10103034);
    Actor* actor = (Actor*)*holder;
    actor->flags &= 0x7FFFFFFF;
}

extern "C" bool fn_02660124(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02660130(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0266013c(void* p) { return false; }

extern "C" bool fn_02660144(void* p) { return false; }

extern "C" bool fn_0266014c(void* p) { return true; }

extern "C" bool fn_02660154(void* p) { return false; }

extern "C" bool fn_0266015c(void* p) { return false; }

extern "C" bool fn_02660164(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0266017c(const void* object) {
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

extern "C" void* fn_02660184(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026601a4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026601ac(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c290, data_1048c294, data_10102ee4, Token,
                            data_10485ed8, data_10486e88, data_10102ed4, Token, data_10485ed0,
                            data_10486d38, data_10102ec4);

extern "C" bool fn_026601b8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
