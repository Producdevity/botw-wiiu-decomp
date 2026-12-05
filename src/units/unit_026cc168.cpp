#include "botw/teardown.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025a86c0(void*, const void*);

extern "C" unsigned char data_10112ba0[];

extern "C" void* fn_026cbca0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(80);
        if (!storage)
            return storage;
    }
    fn_025a86c0(storage, arg);
    *(const void**)((char*)storage + 12) = data_10112ba0;
    return storage;
}

extern "C" void fn_025a872c(void* object, unsigned flags);

extern "C" void fn_026cbd04(void* object, unsigned flags) {
    teardown::destroy<fn_025a872c, 0, 0>(object, flags);
}

extern "C" bool fn_026cc2c8(void*) { return false; }

extern "C" bool fn_026cc2d0(void*) { return false; }

extern "C" bool fn_026cc2d8(void* p) { return true; }

extern "C" bool fn_026cc2e0(void*, void*) { return true; }

extern "C" bool fn_026cc2e8(void* p) { return false; }

extern "C" bool fn_026cc2f0(void* p) { return false; }

extern "C" bool fn_026cc2f8(void*) { return true; }

extern "C" void fn_026cc300(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_026cc310(const void* object) {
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

extern "C" void* fn_026cc318(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026cc338(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026cc340(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_026cc34c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_026cc388(void* p) { return true; }

typedef bool (*Query)(void*);

extern "C" bool fn_026cc390(void* p) {
    void* const* vtable = *(void* const* const*)((char*)p + 12);
    return !((Query)vtable[83])(p);
}

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048c69c, data_1048c6a0, data_10112b4c, Pointer,
                            data_1048bcb0, data_1048bcb4, data_10112b3c, Pointer, data_1048b288,
                            data_1048b284, data_10112b1c, Token, data_10485ed8, data_10486e88,
                            data_10112b0c, Token, data_10485ed0, data_10486d38, data_10112afc);

extern "C" bool fn_026cc3c8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
