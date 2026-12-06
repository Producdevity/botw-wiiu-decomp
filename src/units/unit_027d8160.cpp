#include "botw/teardown.h"
#include "botw/lookup_copy.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0289d3e0(void* object, unsigned flags);

extern "C" void fn_027d7360(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0289d3e0, 0, 0>(object, release_flags);
}

extern "C" int fn_0289d434(void);

extern "C" int fn_027d73b4(void* self) {
    char* object = (char*)self;
    if (fn_0289d434() == 0) {
        return 0;
    }
    *(int*)(object + 0x98) = 0;
    return 1;
}

extern "C" bool fn_027d8388(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_027d84fc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027d8508(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027d8514(void* p) { return false; }

extern "C" bool fn_027d851c(void* p) { return false; }

extern "C" bool fn_027d8524(void* p) { return true; }

extern "C" bool fn_027d852c(void* p) { return false; }

extern "C" bool fn_027d8534(void* p) { return false; }

extern "C" bool fn_027d853c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_027d86a0(const void* object) {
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

extern "C" void* fn_027d86a8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027d86c8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027d86d0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_027d86dc(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_027d8718(void* p) { return true; }

typedef bool (*Query)(void*);

extern "C" bool fn_027d8720(void* p) {
    void* const* vtable = *(void* const* const*)((char*)p + 12);
    return !((Query)vtable[83])(p);
}

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048cf18, data_1048cf1c, data_10133c2c, Pointer,
                            data_1048c65c, data_1048c660, data_10133c1c, Pointer, data_1048b288,
                            data_1048b284, data_10133bfc, Token, data_10485ed8, data_10486e88,
                            data_10133bec, Token, data_10485ed0, data_10486d38, data_10133bdc);

extern "C" bool fn_027d8758(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
