#include "botw/ghs_intrinsics.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_026f7208(void* object, unsigned flags) {
    if (object) {
        fn_0378da14(static_cast<unsigned char*>(object) + 0x104);
        fn_0378da14(static_cast<unsigned char*>(object) + 0xf8);
        fn_037b7d90(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void fn_02592d54(void* object);

extern "C" void fn_026f8144(void* object);

extern "C" void fn_026f9748(void* object) {
    __schedule_barrier();
    fn_02592d54(object);
    fn_026f8144(object);
}

extern "C" bool fn_026fa6e0(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_026fa854(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026fa860(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026fa86c(void* p) { return false; }

extern "C" bool fn_026fa874(void* p) { return false; }

extern "C" bool fn_026fa87c(void* p) { return true; }

extern "C" bool fn_026fa884(void* p) { return false; }

extern "C" bool fn_026fa88c(void* p) { return false; }

extern "C" bool fn_026fa894(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_026fab44(const void* object) {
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

extern "C" void* fn_026fab4c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026fab6c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026fab74(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b788, data_1048b78c, data_1011991c, Pointer,
                            data_1048b5e0, data_1048b5e4, data_101198fc, Pointer, data_10485ed8,
                            data_10486e88, data_101198ec, Pointer, data_10485ed0, data_10486d38,
                            data_101198dc);

extern "C" bool fn_026fabc4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
