#include "botw/teardown.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0276d84c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_0276da30(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" const float data_1012984c;

extern "C" bool fn_0276e7e0(void* p) { return !(*(float*)((char*)p + 68) > data_1012984c); }

extern "C" bool fn_0276f0c4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0276f108(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0276f27c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0276f288(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0276f294(void* p) { return false; }

extern "C" bool fn_0276f29c(void* p) { return false; }

extern "C" bool fn_0276f2a4(void* p) { return true; }

extern "C" bool fn_0276f2ac(void* p) { return true; }

extern "C" bool fn_0276f2b4(void* p) { return false; }

extern "C" bool fn_0276f2bc(void* p) { return false; }

extern "C" bool fn_0276f2c4(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0276f5b8(const void* object) {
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

extern "C" void* fn_0276f5c0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0276f5e0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0276f5e8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ccd8, data_1048ccd4, data_101297c0, Token,
                            data_10485ed8, data_10486e88, data_10129788, Token, data_10485ed0,
                            data_10486d38, data_10129778);

extern "C" bool fn_0276f5f4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
