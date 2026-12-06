#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02545f4c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02546094(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" int fn_025460e8() { return 1; }

extern "C" unsigned char data_100db5d8[];

extern "C" unsigned char data_100db5d0[];

extern "C" unsigned char data_100db5e4[];

extern "C" unsigned char data_100db5c8[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

struct Fn02547210Self {
    unsigned char unknown_0[32];
    void* params[4];
};

extern "C" void fn_02547210(Fn02547210Self* self) {
    SafeString key;
    const SafeString* k = &key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_100db5d8;
    if (true) {
        fn_030e9b44(self, &self->params[0], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100db5d0;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100db5e4;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100db5c8;
    }
    fn_030e9be0(self, &self->params[3], k);
}

extern "C" bool fn_025475b8(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0254772c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02547738(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02547744(void* p) { return false; }

extern "C" bool fn_0254774c(void* p) { return false; }

extern "C" bool fn_02547754(void* p) { return true; }

extern "C" bool fn_0254775c(void* p) { return false; }

extern "C" bool fn_02547764(void* p) { return false; }

extern "C" bool fn_0254776c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_025478d0(const void* object) {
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

extern "C" void* fn_025478d8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025478f8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02547900(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b854, data_1048b850, data_100db544, Token,
                            data_10485ed8, data_10486e88, data_100db534, Token, data_10485ed0,
                            data_10486d38, data_100db524);

extern "C" bool fn_0254790c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
