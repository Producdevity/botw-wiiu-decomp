#include "botw/virtual_child_forwarding.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

extern "C" void* fn_02780658(void* p) { return (char*)p + 628; }

extern "C" bool fn_02780a88(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" void fn_0278374c(void* p, unsigned* q) {
    if (q) {
        const unsigned* s = *(const unsigned**)((char*)p + 600);
        q[0] = s[0];
        q[1] = s[1];
        q[2] = s[2];
    }
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02783b08(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

extern "C" bool fn_02783b34(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02783b78(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02783cec(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02783cf8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02783d04(void* p) { return false; }

extern "C" bool fn_02783d0c(void* p) { return false; }

extern "C" bool fn_02783d14(void* p) { return true; }

extern "C" bool fn_02783d1c(void* p) { return false; }

extern "C" bool fn_02783d24(void* p) { return false; }

extern "C" bool fn_02783d2c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02784020(const void* object) {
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

extern "C" void* fn_02784028(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02784048(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02784050(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3_IS(Chain, Pointer, data_104877e8, data_104877e4, data_1012b96c, Pointer,
                               data_104877e0, data_104877dc, data_1012b97c, Pointer, data_10485ecc,
                               data_10487120, data_1012b93c);

extern "C" bool fn_027840d4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_02784190(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
