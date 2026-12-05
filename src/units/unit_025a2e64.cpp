#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_025a2864(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_025a28b8(void* p) { return false; }

extern "C" void fn_025df250(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0378da14(void* handle);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0378da14((char*)object + 0xE8);
        fn_025df250(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_025a2a44(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_025a3810(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025a381c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025a3828(void* p) { return false; }

extern "C" bool fn_025a3830(void* p) { return false; }

extern "C" bool fn_025a3838(void* p) { return true; }

extern "C" bool fn_025a3840(void* p) { return false; }

extern "C" bool fn_025a3848(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_025a3860(const void* object) {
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
    unsigned char storage[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_025a3868(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025a3888(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025a3890(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_025a389c(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" void* fn_025a38dc(void* p) { return (char*)p + 16; }

extern "C" bool fn_025a38e4(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048bc90, data_1048bc94, data_100e9c4c, Pointer,
                            data_1048bc88, data_1048bc8c, data_100e9bfc, Pointer, data_10485ed8,
                            data_10486e88, data_100e9bec, Pointer, data_10485ed0, data_10486d38,
                            data_100e9bdc);

extern "C" bool fn_025a3920(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
