#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10166fcc[];

extern "C" void* fn_02924d20(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_10166fcc;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02924d8c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02924de0(void*, void*) { return true; }

extern "C" void fn_0292527c(void*) {}

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" unsigned char data_10166fac[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02925280(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10166fac;
    }
    fn_030e9d18(self, (char*)self + 32, &key);
}

extern "C" bool fn_029255f4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02925600(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0292560c(void*) { return false; }

extern "C" bool fn_02925614(void*) { return false; }

extern "C" bool fn_0292561c(void* p) { return true; }

extern "C" bool fn_02925624(void* p) { return false; }

extern "C" bool fn_0292562c(void* p) { return false; }

extern "C" bool fn_02925634(void*) { return true; }

extern "C" void fn_0292563c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02925798(const void* object) {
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

extern "C" void* fn_029257a0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_029257c0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_029257c8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048dedc, data_1048dee0, data_10166f3c, Token,
                            data_10485ed8, data_10486e88, data_10166f2c, Token, data_10485ed0,
                            data_10486d38, data_10166f1c);

extern "C" bool fn_029257d4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
