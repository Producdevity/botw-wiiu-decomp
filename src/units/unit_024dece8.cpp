#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_024de950(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

typedef int s32;

extern "C" void fn_030ea11c(void*, void*, void*);

extern "C" void fn_03277204(void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_100cb520;

namespace {
struct Object {
    char unknown_0[0x24];
    char member;
};
} // namespace

extern "C" void fn_024deb20(void* object) {
    struct {
        const void* first;
        const void* second;
    } registration;

    fn_03277204(object);
    registration.second = &data_10263910;
    registration.first = &data_100cb520;
    fn_030ea11c(object, &((Object*)object)->member, &registration.first);
}

extern "C" bool fn_024dee34(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024dee40(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024dee4c(void* p) { return false; }

extern "C" bool fn_024dee54(void* p) { return false; }

extern "C" bool fn_024dee5c(void* p) { return true; }

extern "C" bool fn_024dee64(void* p) { return false; }

extern "C" bool fn_024dee6c(void* p) { return false; }

extern "C" bool fn_024dee74(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_024dee8c(const void* object) {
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

extern "C" void* fn_024dee94(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_024deeb4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024deebc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_024deec8(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b30c, data_1048b310, data_100cb4a8, Pointer,
                            data_1048b304, data_1048b308, data_100cb498, Pointer, data_10485ed8,
                            data_10486e88, data_100cb488, Pointer, data_10485ed0, data_10486d38,
                            data_100cb478);

extern "C" bool fn_024deed0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
