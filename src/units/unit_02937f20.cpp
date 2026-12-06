#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02937bfc(void*, void*) { return true; }

extern "C" void fn_02937e88(void*) {}

extern "C" unsigned char data_1016af3c[];

extern "C" unsigned char data_1016af4c[];

extern "C" unsigned char data_1016af58[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9d18(const void*, void*, const void*);

extern "C" void fn_030e9ff4(void*, void*, const SafeString*);

extern "C" void fn_02937e8c(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_1016af4c;
            key.string = (const char*)data_1016af3c;
            key_ref = &key;
            fn_030e9d18(self, (char*)self + 32, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9ff4(self, (char*)self + 36, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1016af58;
    }
    last_ref = key_ref;
    fn_030e9ff4(self, (char*)self + 40, last_ref);
}

extern "C" unsigned data_104f2898;

extern "C" float data_104f289c;

extern "C" float data_104f28a0;

extern "C" unsigned data_104f28a4;

extern "C" const float data_1016af64;

extern "C" const float data_1016af68;

extern "C" void fn_02937f20() {
    data_104f2898 = 0;
    data_104f289c = data_1016af64;
    data_104f28a0 = data_1016af68;
    data_104f28a4 = 0x8004efu;
}

extern "C" bool fn_02937f60(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02937f6c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02937f78(void*) { return false; }

extern "C" bool fn_02937f80(void*) { return false; }

extern "C" bool fn_02937f88(void* p) { return true; }

extern "C" bool fn_02937f90(void* p) { return false; }

extern "C" bool fn_02937f98(void* p) { return false; }

extern "C" bool fn_02937fa0(void*) { return true; }

extern "C" void fn_02937fa8(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02937fb8(const void* object) {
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

extern "C" void* fn_02937fc0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02937fe0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02937fe8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e090, data_1048e094, data_1016af08, Token,
                            data_10485ed8, data_10486e88, data_1016aef8, Token, data_10485ed0,
                            data_10486d38, data_1016aee8);

extern "C" bool fn_02937ff4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
