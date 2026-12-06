#include "botw/teardown.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_025980d0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_02598124(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_02598160(void* p) { return true; }

typedef bool (*Query)(void*);

extern "C" bool fn_02598168(void* p) {
    void* const* vtable = *(void* const* const*)((char*)p + 12);
    return !((Query)vtable[83])(p);
}

extern "C" void fn_02598230(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02598284(void* p) { return true; }

extern "C" bool fn_025984e8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025984f4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02598500(void* p) { return false; }

extern "C" bool fn_02598508(void* p) { return false; }

extern "C" bool fn_02598510(void* p) { return true; }

extern "C" bool fn_02598518(void* p) { return false; }

extern "C" bool fn_02598520(void* p) { return false; }

extern "C" bool fn_02598528(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02598540(const void* object) {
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

extern "C" void* fn_02598548(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02598568(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02598570(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0259857c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_025985b8(void* p) { return true; }

extern "C" bool fn_025985c0(void* p) {
    void* const* vtable = *(void* const* const*)((char*)p + 12);
    return !((Query)vtable[83])(p);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048bc28, data_1048bc2c, data_100e85d4, Pointer,
                            data_1048b288, data_1048b284, data_100e85c4, Pointer, data_10485ed8,
                            data_10486e88, data_100e85b4, Pointer, data_10485ed0, data_10486d38,
                            data_100e85a4);

extern "C" bool fn_025985f8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
