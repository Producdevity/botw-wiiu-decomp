#include "botw/ghs_intrinsics.h"
#include "botw/descriptor_predicate.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0283c368(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0283c374(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0283c380(void* p) { return false; }

extern "C" bool fn_0283c388(void* p) { return false; }

extern "C" bool fn_0283c390(void* p) { return true; }

extern "C" bool fn_0283c398(void* p) { return false; }

extern "C" bool fn_0283c3a0(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0283c3b8(const void* object) {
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

extern "C" void* fn_0283c3c0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0283c3e0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0283c3e8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_0283c3f4(void* p) { return (char*)p + 16; }

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0378da14(void* handle);

namespace {
inline void destroy(void* object, int flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0378da14((char*)object + 0x14);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_0283c3fc(void* object, unsigned flags) { destroy(object, flags); }

extern "C" char data_10142b68[];

extern "C" char data_10263910[];

extern "C" bool fn_0283c44c(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_10142b68;
    return fn_037b82e8(receiver, &descriptor);
}

extern "C" char data_10142a60[];

extern "C" bool fn_0283c4f8(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_10142a60;
    return fn_037b82e8(receiver, &descriptor);
}

extern "C" bool fn_0283c5b4(void* p) { return false; }

extern "C" bool fn_0283c5bc(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048d520, data_1048d524, data_10142b18, Pointer,
                            data_1048d0f8, data_1048d0fc, data_10142ac8, Pointer, data_104892c8,
                            data_1048b1fc, data_10142a90, Token, data_10485ed8, data_10486e88,
                            data_10142a80, Token, data_10485ed0, data_10486d38, data_10142a70);

extern "C" bool fn_0283c5c4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
