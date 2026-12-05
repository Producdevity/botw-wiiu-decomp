#include "botw/teardown.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0254a220(void*, const void*);

extern "C" unsigned char data_100dc3fc[];

extern "C" void* fn_0254b42c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(44);
        if (!storage)
            return storage;
    }
    fn_0254a220(storage, arg);
    *(const void**)((char*)storage + 12) = data_100dc3fc;
    return storage;
}

extern "C" void fn_0254a2ac(void* object, unsigned flags);

extern "C" void fn_0254b490(void* object, unsigned flags) {
    teardown::destroy<fn_0254a2ac, 0, 0>(object, flags);
}

extern "C" bool fn_0254b4e4(void*, void*) { return true; }

extern "C" void fn_0254b4f4(void*) {}

extern "C" bool fn_0254b67c(void*) { return false; }

extern "C" bool fn_0254b684(void*) { return false; }

extern "C" bool fn_0254b68c(void* p) { return true; }

extern "C" bool fn_0254b694(void* p) { return false; }

extern "C" bool fn_0254b69c(void* p) { return false; }

extern "C" bool fn_0254b6a4(void*) { return true; }

extern "C" void fn_0254b6ac(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0254b6bc(const void* object) {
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

extern "C" void* fn_0254b6c4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0254b6e4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0254b6ec(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0254b6f8(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_0254b734(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" bool fn_0254b770(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b894, data_1048b890, data_100dc3d8, Pointer,
                            data_1048b880, data_1048b884, data_100dc3c8, Pointer, data_10485ed8,
                            data_10486e88, data_100dc3b8, Pointer, data_10485ed0, data_10486d38,
                            data_100dc3a8);

extern "C" bool fn_0254b7ac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
