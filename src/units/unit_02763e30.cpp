#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10127940[];

extern "C" void* fn_02763abc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_10127940;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned char*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02763b2c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" void* fn_02763b80(void* object) {
    char* field = (char*)object + 36;
    *(unsigned char*)field = 1;
    return (void*)1;
}

extern "C" void fn_02763dec(void*) {}

extern "C" void fn_030ea0cc(void*, void*, void*);

extern "C" unsigned char data_10127928[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02763df0(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10127928;
    }
    fn_030ea0cc(self, (char*)self + 32, &key);
}

extern "C" unsigned data_104e30ec;

extern "C" float data_104e30f0;

extern "C" float data_104e30f4;

extern "C" unsigned data_104e30f8;

extern "C" const float data_10127938;

extern "C" const float data_1012793c;

extern "C" void fn_02763e30() {
    data_104e30ec = 0;
    data_104e30f0 = data_10127938;
    data_104e30f4 = data_1012793c;
    data_104e30f8 = 0x8004efu;
}

extern "C" bool fn_02763e70(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02763e7c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02763e88(void*) { return false; }

extern "C" bool fn_02763e90(void*) { return false; }

extern "C" bool fn_02763e98(void* p) { return true; }

extern "C" bool fn_02763ea0(void* p) { return false; }

extern "C" bool fn_02763ea8(void* p) { return false; }

extern "C" bool fn_02763eb0(void*) { return true; }

extern "C" void fn_02763eb8(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02763ec8(const void* object) {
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

extern "C" void* fn_02763ed0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02763ef0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02763ef8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048cc50, data_1048cc54, data_101278f4, Token,
                            data_10485ed8, data_10486e88, data_101278e4, Token, data_10485ed0,
                            data_10486d38, data_101278d4);

extern "C" bool fn_02763f04(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
