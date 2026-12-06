#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_025d56b4(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_025d57b0(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_025d62e0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025d62ec(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025d62f8(void* p) { return false; }

extern "C" bool fn_025d6300(void* p) { return false; }

extern "C" bool fn_025d6308(void* p) { return true; }

extern "C" bool fn_025d6310(void* p) { return true; }

extern "C" bool fn_025d6318(void* p) { return false; }

extern "C" bool fn_025d6320(void* p) { return false; }

extern "C" bool fn_025d6328(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_025d6340(const void* object) {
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

extern "C" void* fn_025d6348(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025d6368(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025d6370(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_025d637c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_025d63b8(void* p) { return true; }

typedef bool (*Query)(void*);

extern "C" bool fn_025d63c0(void* p) {
    void* const* vtable = *(void* const* const*)((char*)p + 12);
    return !((Query)vtable[83])(p);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048bde0, data_1048bddc, data_100ef810, Pointer,
                            data_1048b288, data_1048b284, data_100ef800, Pointer, data_10485ed8,
                            data_10486e88, data_100ef7f0, Pointer, data_10485ed0, data_10486d38,
                            data_100ef7e0);

extern "C" bool fn_025d63f8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
