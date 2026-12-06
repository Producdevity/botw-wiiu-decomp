#include "botw/virtual_child_forwarding.h"
#include "botw/safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_025a0408(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" unsigned char data_100e99a8[];

extern "C" unsigned char data_100e99bc[];

extern "C" unsigned char data_100e99d0[];

extern "C" unsigned char data_100e99e8[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

struct EnemyDefaultReaction {
    unsigned char unknown_0[32];
    void* params[4];
};

extern "C" void fn_025a1c34(EnemyDefaultReaction* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_100e99a8;
    if (true) {
        fn_030e9b44(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100e99bc;
    }
    if (true) {
        fn_030e9b44(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100e99d0;
    }
    if (true) {
        fn_030e9b44(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100e99e8;
    }
    fn_030e9d18(self, &self->params[3], &key);
}

extern "C" bool fn_025a244c(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_025a25c0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025a25cc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025a25d8(void* p) { return false; }

extern "C" bool fn_025a25e0(void* p) { return false; }

extern "C" bool fn_025a25e8(void* p) { return true; }

extern "C" bool fn_025a25f0(void* p) { return true; }

extern "C" bool fn_025a25f8(void* p) { return false; }

extern "C" bool fn_025a2600(void* p) { return false; }

extern "C" bool fn_025a2608(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_025a276c(const void* object) {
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

extern "C" void* fn_025a2774(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025a2794(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025a279c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b1d4, data_1048b1d8, data_100e9760, Token,
                            data_10485ed8, data_10486e88, data_100e9750, Token, data_10485ed0,
                            data_10486d38, data_100e9740);

extern "C" bool fn_025a27a8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
