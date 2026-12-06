#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02583ba8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" void fn_02583c90(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02583ce4(void* p) { return true; }

extern "C" unsigned char data_100e52b8[];

extern "C" unsigned char data_100e52c0[];

extern "C" unsigned char data_100e52d8[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ea03c(void*, void*, void*);

extern "C" void fn_0258416c(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_100e52c0;
            key.string = (const char*)data_100e52b8;
            key_ref = &key;
            fn_030ea03c(self, (char*)self + 32, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030ea03c(self, (char*)self + 36, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100e52d8;
    }
    last_ref = key_ref;
    fn_030ea03c(self, (char*)self + 40, last_ref);
}

extern "C" bool fn_0258434c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02584358(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02584364(void* p) { return false; }

extern "C" bool fn_0258436c(void* p) { return false; }

extern "C" bool fn_02584374(void* p) { return true; }

extern "C" bool fn_0258437c(void* p) { return false; }

extern "C" bool fn_02584384(void* p) { return false; }

extern "C" bool fn_0258438c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_025843a4(const void* object) {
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

extern "C" void* fn_025843ac(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025843cc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025843d4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bb40, data_1048bb44, data_100e5260, Token,
                            data_10485ed8, data_10486e88, data_100e5250, Token, data_10485ed0,
                            data_10486d38, data_100e5240);

extern "C" bool fn_025843e0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
