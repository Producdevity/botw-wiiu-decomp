#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

extern "C" bool fn_02514f30(const unsigned char*) { return false; }

extern "C" bool fn_02514fc4(void* p) { return true; }

extern "C" unsigned char data_100d4ee4[];

extern "C" unsigned char data_100d4ef0[];

extern "C" unsigned char data_100d4f00[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" bool fn_030e9d18(const void*, void*, const void*);

extern "C" void fn_02515b88(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_100d4ef0;
            key.string = (const char*)data_100d4ee4;
            key_ref = &key;
            fn_030e9be0(self, (char*)self + 32, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9d18(self, (char*)self + 36, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100d4f00;
    }
    last_ref = key_ref;
    fn_030e9d18(self, (char*)self + 40, last_ref);
}

extern "C" bool fn_02515e74(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02515e80(void* p) { return false; }

extern "C" bool fn_02515e88(void* p) { return false; }

extern "C" bool fn_02515e90(void* p) { return true; }

extern "C" bool fn_02515e98(void* p) { return false; }

extern "C" bool fn_02515ea0(void* p) { return false; }

extern "C" bool fn_02515ea8(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02515ec0(const void* object) {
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

extern "C" void* fn_02515ec8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02515ee8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02515ef0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b64c, data_1048b650, data_100d4e04, Token,
                            data_10485ed8, data_10486e88, data_100d4df4, Token, data_10485ed0,
                            data_10486d38, data_100d4de4);

extern "C" bool fn_02515efc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02515fb8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}
