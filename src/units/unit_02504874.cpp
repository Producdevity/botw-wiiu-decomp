#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0327a840(void* object, unsigned flags);

extern "C" void fn_02504170(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0327a840, 0, 0>(object, release_flags);
}

extern "C" void fn_0327d5ac(void*);

extern "C" void fn_02504258(void* context);

extern "C" void fn_025043a0(void* context) {
    __schedule_barrier();
    fn_0327d5ac(context);
    fn_02504258(context);
}

extern "C" bool fn_02504a9c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02504aa8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02504ab4(void* p) { return false; }

extern "C" bool fn_02504abc(void* p) { return false; }

extern "C" bool fn_02504ac4(void* p) { return true; }

extern "C" bool fn_02504acc(void* p) { return false; }

extern "C" bool fn_02504ad4(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02504aec(const void* object) {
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

extern "C" void* fn_02504af4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02504b14(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02504b1c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02504b28(const unsigned char*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b528, data_1048b52c, data_100d1b60, Pointer,
                            data_1048b520, data_1048b524, data_100d1b50, Pointer, data_10485ed8,
                            data_10486e88, data_100d1b40, Pointer, data_10485ed0, data_10486d38,
                            data_100d1b30);

extern "C" bool fn_02504b30(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
