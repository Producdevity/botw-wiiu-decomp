#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

struct Prefix_02711e70 {
    unsigned char unknown_0[748];
};
struct Tail_02711e70 {
    unsigned char unknown_00[4];
    unsigned char handle[12];
};
struct Opaque_02711e70 : Prefix_02711e70, Tail_02711e70 {};
extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_026fad78(void* object, int flags);

extern "C" void fn_02711e70(Opaque_02711e70* object, unsigned flags) {
    if (object) {
        Tail_02711e70& tail = *object;
        if (&tail)
            fn_0378da14(object->handle);
        fn_026fad78(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void* const data_1011b3b0[];

extern "C" void* fn_02711ed4(void* p, int index) { return data_1011b3b0[index]; }

extern "C" bool fn_02713c18(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02713c24(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02713c30(void* p) { return false; }

extern "C" bool fn_02713c38(void* p) { return false; }

extern "C" bool fn_02713c40(void* p) { return true; }

extern "C" bool fn_02713c48(void* p) { return false; }

extern "C" bool fn_02713c50(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02713db4(const void* object) {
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

extern "C" void* fn_02713dbc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02713ddc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02713de4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3_NONZERO(Chain, Pointer, data_10487c48, data_10487c4c, data_1011b350,
                                    Pointer, data_10487c50, data_10487c54, data_1011b3a0, Pointer,
                                    data_10485ecc, data_10487120, data_1011b2c0);

extern "C" bool fn_02713e68(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_02713f24(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_0378da14(receiver + 4);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_02713f7c(void* p) { return true; }

extern "C" bool fn_02713f84(void* p) { return false; }
