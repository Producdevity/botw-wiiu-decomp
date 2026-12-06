#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_027e48f8(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_027e494c(void* p) { return true; }

namespace {
struct Inner {
    char unknown_0[0x10];
    int flags;
};

struct Owner {
    char unknown_0[0x3B0];
    Inner* inner;
};
} // namespace

extern "C" void fn_027e4fc0(void** object) {
    Inner* inner = ((Owner*)*object)->inner;
    inner->flags &= ~0x40;
}

extern "C" unsigned char data_1013603c[];

extern "C" unsigned char data_1013602c[];

extern "C" unsigned char data_1013604c[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" void fn_027e4fd8(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_1013602c;
            key.string = (const char*)data_1013603c;
            key_ref = &key;
            fn_030e9b44(self, (char*)self + 32, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9be0(self, (char*)self + 36, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1013604c;
    }
    last_ref = key_ref;
    fn_030e9be0(self, (char*)self + 40, last_ref);
}

extern "C" unsigned data_104e5a84;

extern "C" float data_104e5a88;

extern "C" float data_104e5a8c;

extern "C" unsigned data_104e5a90;

extern "C" const float data_1013605c;

extern "C" const float data_10136060;

extern "C" void fn_027e506c() {
    data_104e5a84 = 0;
    data_104e5a88 = data_1013605c;
    data_104e5a8c = data_10136060;
    data_104e5a90 = 0x8004efu;
}

extern "C" bool fn_027e50ac(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_027e5220(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027e522c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027e5238(void* p) { return false; }

extern "C" bool fn_027e5240(void* p) { return false; }

extern "C" bool fn_027e5248(void* p) { return true; }

extern "C" bool fn_027e5250(void* p) { return false; }

extern "C" bool fn_027e5258(void* p) { return false; }

extern "C" bool fn_027e5260(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_027e53c4(const void* object) {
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

extern "C" void* fn_027e53cc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027e53ec(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027e53f4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048cfb0, data_1048cfac, data_10135fd0, Token,
                            data_10485ed8, data_10486e88, data_10135fc0, Token, data_10485ed0,
                            data_10486d38, data_10135fb0);

extern "C" bool fn_027e5400(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
