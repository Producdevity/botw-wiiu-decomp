#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02767e80(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_02767ebc(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

typedef int s32;

extern "C" void fn_025b8498(void*);

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_101286a0;

namespace {
struct Fn027683c0Self {
    char unknown_0[0x40];
    char member_40[1];
};

struct Fn027683c0Self2 {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_027683c0(void* object) {
    Fn027683c0Self2 pair;

    fn_025b8498(object);
    pair.second = &data_10263910;
    pair.first = &data_101286a0;
    fn_030ea284(object, static_cast<Fn027683c0Self*>(object)->member_40, &pair.first);
}

extern "C" bool fn_02768478(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02768484(void* p) { return false; }

extern "C" bool fn_0276848c(void* p) { return false; }

extern "C" bool fn_02768494(void* p) { return true; }

extern "C" bool fn_0276849c(void* p) { return false; }

extern "C" bool fn_027684a4(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_027684bc(const void* object) {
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

extern "C" void* fn_027684c4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027684e4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027684ec(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048cc80, data_1048cc84, data_10128658, Pointer,
                            data_1048bd38, data_1048bd34, data_10128648, Pointer, data_10485ed8,
                            data_10486e88, data_10128610, Pointer, data_10485ed0, data_10486d38,
                            data_10128600);

extern "C" bool fn_027685a0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
