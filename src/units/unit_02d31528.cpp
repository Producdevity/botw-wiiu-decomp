#include "botw/teardown.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02d309e4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_02d30a38(void* p) { return false; }

extern "C" bool fn_02d30a40(void* p) { return true; }

extern "C" bool fn_02d30ac4(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" void fn_02d75480(void*);

extern "C" void fn_0378b1f0(void*, void*);

extern "C" void fn_0379884c(void*, void*);

namespace {
struct Object {
    void* owner;
    char unknown_4[0x1C];
    char block_20[0x70];
    unsigned char flag_90;
};
} // namespace

extern "C" void fn_02d314d4(void* object) {
    if (((Object*)object)->flag_90 != 0) {
        fn_0379884c(((Object*)object)->owner, ((Object*)object)->block_20);
    }
    fn_0378b1f0(((Object*)object)->owner, 0);
    fn_02d75480(((Object*)object)->owner);
}

extern "C" bool fn_02d31750(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02d3175c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02d31768(void* p) { return false; }

extern "C" bool fn_02d31770(void* p) { return false; }

extern "C" bool fn_02d31778(void* p) { return true; }

extern "C" bool fn_02d31780(void* p) { return false; }

extern "C" bool fn_02d31788(void* p) { return false; }

extern "C" bool fn_02d31790(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02d317a8(const void* object) {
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

extern "C" void* fn_02d317b0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02d317d0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02d317d8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1049023c, data_10491284, data_101e2660, Token,
                            data_10485ed8, data_10486e88, data_101e2650, Token, data_10485ed0,
                            data_10486d38, data_101e2640);

extern "C" bool fn_02d317e4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
