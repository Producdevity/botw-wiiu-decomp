#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02622004(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_02622058(void* p) { return true; }

extern "C" void fn_025a1ce8(void*, void*);

extern "C" void fn_02622060(void* self, void* params) { fn_025a1ce8(self, params); }

extern "C" bool fn_02623520(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0262352c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02623538(void* p) { return false; }

extern "C" bool fn_02623540(void* p) { return false; }

extern "C" bool fn_02623548(void* p) { return true; }

extern "C" bool fn_02623550(void* p) { return false; }

extern "C" bool fn_02623558(void* p) { return false; }

extern "C" bool fn_02623560(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02623578(const void* object) {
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

extern "C" void* fn_02623580(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026235a0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026235a8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_026235b4(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c02c, data_1048c030, data_100f959c, Pointer,
                            data_1048b1d4, data_1048b1d8, data_100f958c, Pointer, data_10485ed8,
                            data_10486e88, data_100f957c, Pointer, data_10485ed0, data_10486d38,
                            data_100f956c);

extern "C" bool fn_026235bc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
