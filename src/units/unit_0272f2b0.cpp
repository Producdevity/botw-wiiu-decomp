#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

extern "C" void fn_0272e8e0(void* object) { *(int*)(*(char**)((char*)object + 60)) = 0; }

extern "C" bool fn_0272f3fc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0272f408(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0272f414(void* p) { return false; }

extern "C" bool fn_0272f41c(void* p) { return false; }

extern "C" bool fn_0272f424(void* p) { return true; }

extern "C" bool fn_0272f42c(void* p) { return false; }

extern "C" bool fn_0272f434(void* p) { return false; }

extern "C" bool fn_0272f43c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0272f454(const void* object) {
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

extern "C" void* fn_0272f45c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0272f47c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0272f484(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3_NONZERO(Chain, Pointer, data_10487c48, data_10487c4c, data_1011f684,
                                    Pointer, data_10487c50, data_10487c54, data_1011f6a4, Pointer,
                                    data_10485ecc, data_10487120, data_1011f614);

extern "C" bool fn_0272f508(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0272f5c4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_0378da14(receiver + 4);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}
