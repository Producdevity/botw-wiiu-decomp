#include "botw/teardown.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02919844(void*, const void*);

extern "C" unsigned char data_10166214[];

extern "C" void* fn_029214b4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    fn_02919844(storage, arg);
    *(const void**)((char*)storage + 12) = data_10166214;
    return storage;
}

extern "C" void fn_029198b0(void* object, unsigned flags);

extern "C" void fn_02921518(void* object, unsigned flags) {
    teardown::destroy<fn_029198b0, 0, 0>(object, flags);
}

extern "C" bool fn_029216ac(void*) { return false; }

extern "C" bool fn_029216b4(void*) { return false; }

extern "C" bool fn_029216bc(void* p) { return true; }

extern "C" bool fn_029216c4(void* p) { return false; }

extern "C" bool fn_029216cc(void* p) { return false; }

extern "C" bool fn_029216d4(void*) { return true; }

extern "C" void fn_029216dc(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_029216ec(const void* object) {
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

extern "C" void* fn_029216f4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02921714(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0292171c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02921728(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_02921764(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048de94, data_1048de98, data_101661f8, Pointer,
                            data_1048cf60, data_1048cf5c, data_101661e8, Pointer, data_10485ed8,
                            data_10486e88, data_101661d8, Pointer, data_10485ed0, data_10486d38,
                            data_101661c8);

extern "C" bool fn_029217a0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
