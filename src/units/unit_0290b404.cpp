#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" void* fn_0308e578(unsigned size);

extern "C" int data_10161758;

namespace {
struct Triple {
    int first;
    int second;
    int third;
};

struct Object {
    char unknown_0[0xC];
    int* vtable;
    char unknown_10[0x10];
    Triple list;
    int flag;
};
} // namespace

extern "C" void* fn_0290a6b4(void* self, const void* source) {
    if (self != 0 || (self = fn_0308e578(0x30)) != 0) {
        fn_037b7cf0(self, source);
        Triple* list = &((Object*)self)->list;
        ((Object*)self)->vtable = &data_10161758;
        if (list != 0 || (list = (Triple*)fn_0308e578(sizeof(Triple))) != 0) {
            list->first = 0;
            list->second = 0;
            list->third = 0;
        }
        ((Object*)self)->flag = 0;
    }
    return self;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0290a744(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0290a798(void* p) { return true; }

extern "C" unsigned char data_10161714[];

extern "C" unsigned char data_10161728[];

extern "C" unsigned char data_101616fc[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" void fn_0290b2c8(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_10161728;
            key.string = (const char*)data_10161714;
            key_ref = &key;
            fn_030e9be0(self, (char*)self + 32, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9be0(self, (char*)self + 36, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101616fc;
    }
    last_ref = key_ref;
    fn_030e9be0(self, (char*)self + 40, last_ref);
}

extern "C" bool fn_0290b62c(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" int fn_0290b7a0(void* object) { return (*(unsigned char*)((char*)object + 11)) & 1; }

extern "C" bool fn_0290b7ac(void* p) { return false; }

extern "C" bool fn_0290b7b4(void* p) { return false; }

extern "C" bool fn_0290b7bc(void* p) { return true; }

extern "C" bool fn_0290b7c4(void* p) { return false; }

extern "C" bool fn_0290b7cc(void* p) { return false; }

extern "C" bool fn_0290b7d4(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0290b938(const void* object) {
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

extern "C" void* fn_0290b940(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0290b960(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0290b968(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048dd38, data_1048dd34, data_101615d8, Token,
                            data_10485ed8, data_10486e88, data_101615c8, Token, data_10485ed0,
                            data_10486d38, data_101615b8);

extern "C" bool fn_0290b974(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
