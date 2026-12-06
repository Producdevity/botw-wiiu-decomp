#include "botw/ghs_intrinsics.h"
#include "botw/descriptor_predicate.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02503c4c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02503c58(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02503c64(void* p) { return false; }

extern "C" bool fn_02503c6c(void* p) { return false; }

extern "C" bool fn_02503c74(void* p) { return true; }

extern "C" bool fn_02503c7c(void* p) { return false; }

extern "C" bool fn_02503c84(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02503c9c(const void* object) {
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

extern "C" void* fn_02503ca4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02503cc4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02503ccc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_02503cd8(void* p) { return (char*)p + 16; }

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

extern "C" void fn_02503ce0(void* object, unsigned flags) { destroy(object, flags); }

extern "C" void* fn_02503d30(void* p) { return (char*)p + 16; }

extern "C" char data_100d194c[];

extern "C" char data_10263910[];

extern "C" bool fn_02503d38(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_100d194c;
    return fn_037b82e8(receiver, &descriptor);
}

extern "C" char data_100d1864[];

extern "C" bool fn_02503de4(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_100d1864;
    return fn_037b82e8(receiver, &descriptor);
}

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048b510, data_1048b514, data_100d190c, Pointer,
                            data_1048b508, data_1048b50c, data_100d18e4, Pointer, data_104892c8,
                            data_1048b1fc, data_100d1894, Token, data_10485ed8, data_10486e88,
                            data_100d1884, Token, data_10485ed0, data_10486d38, data_100d1874);

extern "C" bool fn_02503ea0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
