#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1012c494[];

extern "C" void* fn_0278712c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_1012c494;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02787198(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_027871ec(void*, void*) { return true; }

extern "C" void fn_027872c4(void*) {}

extern "C" void fn_030ea0cc(void*, void*, void*);

extern "C" unsigned char data_1012c47c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_027872c8(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1012c47c;
    }
    fn_030ea0cc(self, (char*)self + 32, &key);
}

extern "C" bool fn_0278735c(void*) { return false; }

extern "C" bool fn_02787364(void*) { return false; }

extern "C" bool fn_0278736c(void* p) { return true; }

extern "C" bool fn_02787374(void* p) { return false; }

extern "C" bool fn_0278737c(void* p) { return false; }

extern "C" bool fn_02787384(void*) { return true; }

extern "C" void fn_0278738c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0278739c(const void* object) {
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

extern "C" void* fn_027873a4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027873c4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027873cc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048cdc0, data_1048cdc4, data_1012c44c, Token,
                            data_10485ed8, data_10486e88, data_1012c43c, Token, data_10485ed0,
                            data_10486d38, data_1012c42c);

extern "C" bool fn_027873d8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
