#include "botw/teardown.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02924570(void* p, float* out) {
    const char* q = (const char*)p;
    out[0] = *(const float*)(q + 36);
    out[1] = *(const float*)(q + 40);
    out[2] = *(const float*)(q + 44);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02919844(void*, const void*);

extern "C" unsigned char data_10166dfc[];

extern "C" void* fn_0292458c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    fn_02919844(storage, arg);
    *(const void**)((char*)storage + 12) = data_10166dfc;
    return storage;
}

extern "C" void fn_029198b0(void* object, unsigned flags);

extern "C" void fn_029245f0(void* object, unsigned flags) {
    teardown::destroy<fn_029198b0, 0, 0>(object, flags);
}

extern "C" bool fn_02924b30(void*) { return false; }

extern "C" bool fn_02924b38(void*) { return false; }

extern "C" bool fn_02924b40(void* p) { return true; }

extern "C" bool fn_02924b48(void* p) { return false; }

extern "C" bool fn_02924b50(void* p) { return false; }

extern "C" bool fn_02924b58(void*) { return true; }

extern "C" void fn_02924b60(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02924b70(const void* object) {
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

extern "C" void* fn_02924b78(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02924b98(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02924ba0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02924bac(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_02924be8(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048ded8, data_1048ded4, data_10166d88, Pointer,
                            data_1048cf60, data_1048cf5c, data_10166d78, Pointer, data_10485ed8,
                            data_10486e88, data_10166d68, Pointer, data_10485ed0, data_10486d38,
                            data_10166d58);

extern "C" bool fn_02924c24(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
