#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02730ddc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" void fn_02730ef0(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" unsigned char data_1011ff54[];

extern "C" unsigned char data_1011ff7c[];

extern "C" unsigned char data_1011ff6c[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" void fn_02731320(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_1011ff7c;
            key.string = (const char*)data_1011ff54;
            key_ref = &key;
            fn_030e9b44(self, (char*)self + 32, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9b44(self, (char*)self + 36, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1011ff6c;
    }
    last_ref = key_ref;
    fn_030e9be0(self, (char*)self + 40, last_ref);
}

extern "C" bool fn_02731500(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0273150c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02731518(void* p) { return false; }

extern "C" bool fn_02731520(void* p) { return false; }

extern "C" bool fn_02731528(void* p) { return true; }

extern "C" bool fn_02731530(void* p) { return true; }

extern "C" bool fn_02731538(void* p) { return false; }

extern "C" bool fn_02731540(void* p) { return false; }

extern "C" bool fn_02731548(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02731560(const void* object) {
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

extern "C" void* fn_02731568(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02731588(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02731590(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ca60, data_1048ca64, data_1011fec0, Token,
                            data_10485ed8, data_10486e88, data_1011feb0, Token, data_10485ed0,
                            data_10486d38, data_1011fea0);

extern "C" bool fn_0273159c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
