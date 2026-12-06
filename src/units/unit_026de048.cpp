#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_024de950(void* object, unsigned flags);

extern "C" void fn_026ddc88(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_024de950, 0, 0>(object, release_flags);
}

extern "C" void fn_026ddcdc(void* context);

extern "C" void fn_024deb18(void* context);

extern "C" void fn_026ddf4c(void* context) {
    __schedule_barrier();
    fn_026ddcdc(context);
    fn_024deb18(context);
}

extern "C" void* fn_026de040(void* p) { return (char*)p + 116; }

extern "C" unsigned data_104dec64;

extern "C" float data_104dec68;

extern "C" float data_104dec6c;

extern "C" unsigned data_104dec70;

extern "C" const float data_10115b90;

extern "C" const float data_10115b94;

extern "C" void fn_026de048() {
    data_104dec64 = 0;
    data_104dec68 = data_10115b90;
    data_104dec6c = data_10115b94;
    data_104dec70 = 0x8004efu;
}

extern "C" bool fn_026de088(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026de094(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026de0a0(void* p) { return false; }

extern "C" bool fn_026de0a8(void* p) { return false; }

extern "C" bool fn_026de0b0(void* p) { return true; }

extern "C" bool fn_026de0b8(void* p) { return false; }

extern "C" bool fn_026de0c0(void* p) { return false; }

extern "C" bool fn_026de0c8(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_026de0e0(const void* object) {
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

extern "C" void* fn_026de0e8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026de108(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026de110(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_026de11c(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048c758, data_1048c75c, data_10115b18, Pointer,
                            data_1048b30c, data_1048b310, data_10115b08, Pointer, data_1048b304,
                            data_1048b308, data_10115af8, Token, data_10485ed8, data_10486e88,
                            data_10115ae8, Token, data_10485ed0, data_10486d38, data_10115ad8);

extern "C" bool fn_026de124(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
