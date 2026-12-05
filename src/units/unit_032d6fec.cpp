#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" void fn_033a7030(void*);

extern "C" void* fn_0308e578(unsigned size);

extern "C" int data_102a9de4;

namespace {
struct Triple {
    int first;
    int second;
    int third;
};

struct Object {
    char padding_0[0xC];
    int* vtable;
    char padding_10[0x10];
    Triple list;
    char padding_2C[0x50];
    int flag;
};
} // namespace

extern "C" void* fn_032d672c(void* self, const void* source) {
    if (self != 0 || (self = fn_0308e578(0x80)) != 0) {
        fn_037b7cf0(self, source);
        Triple* list = &((Object*)self)->list;
        ((Object*)self)->vtable = &data_102a9de4;
        if (list != 0 || (list = (Triple*)fn_0308e578(sizeof(Triple))) != 0) {
            list->first = 0;
            list->second = 0;
            list->third = 0;
        }
        fn_033a7030((char*)self + 0x2C);
        ((Object*)self)->flag = 0;
    }
    return self;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_032d67c4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_032d6818(void* p) { return true; }

extern "C" bool fn_032d7040(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_032d7190(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032d719c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032d71a8(void* p) { return false; }

extern "C" bool fn_032d71b0(void* p) { return false; }

extern "C" bool fn_032d71b8(void* p) { return true; }

extern "C" bool fn_032d71c0(void* p) { return false; }

extern "C" bool fn_032d71c8(void* p) { return false; }

extern "C" bool fn_032d71d0(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_032d7378(const void* object) {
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

extern "C" void* fn_032d7380(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_032d73a0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_032d73a8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104901b8, data_10492d20, data_102a9d54, Token,
                            data_10485ed8, data_10486e88, data_102a9d44, Token, data_10485ed0,
                            data_10486d38, data_102a9d34);

extern "C" bool fn_032d73b4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
