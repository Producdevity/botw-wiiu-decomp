#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0291c4e4(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" bool fn_0291c520(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10165298[];

extern "C" void* fn_0291c55c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_10165298;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0291c5c0(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0291c614(void* p) { return true; }

extern "C" void fn_0291cbe0(void*) {}

extern "C" bool fn_0291cc38(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0291cdac(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0291cdb8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0291cdc4(void*) { return false; }

extern "C" bool fn_0291cdcc(void*) { return false; }

extern "C" bool fn_0291cdd4(void* p) { return true; }

extern "C" bool fn_0291cddc(void* p) { return false; }

extern "C" bool fn_0291cde4(void* p) { return false; }

extern "C" bool fn_0291cdec(void*) { return true; }

extern "C" void fn_0291cdf4(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0291cf50(const void* object) {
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

extern "C" void* fn_0291cf58(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0291cf78(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0291cf80(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048de54, data_1048de58, data_1016522c, Token,
                            data_10485ed8, data_10486e88, data_1016521c, Token, data_10485ed0,
                            data_10486d38, data_1016520c);

extern "C" bool fn_0291cf8c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
