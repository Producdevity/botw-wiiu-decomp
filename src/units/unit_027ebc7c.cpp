#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_10137bc4;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_037b7cf0(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_027eba38(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = &data_10137bc4;
    void* member = (char*)storage + 32;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_027ebacc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_027ebb20(void* p) { return true; }

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" unsigned char data_10137bb4[];

extern "C" void fn_027ebc3c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10137bb4;
    }
    fn_030e9aa8(self, (char*)self + 32, &key);
}

extern "C" unsigned data_104e63b0;

extern "C" float data_104e63b4;

extern "C" float data_104e63b8;

extern "C" unsigned data_104e63bc;

extern "C" const float data_10137bbc;

extern "C" const float data_10137bc0;

extern "C" void fn_027ebc7c() {
    data_104e63b0 = 0;
    data_104e63b4 = data_10137bbc;
    data_104e63b8 = data_10137bc0;
    data_104e63bc = 0x8004efu;
}

extern "C" bool fn_027ebcbc(void* p) { return false; }

extern "C" bool fn_027ebcc4(void* p) { return false; }

extern "C" bool fn_027ebccc(void* p) { return true; }

extern "C" bool fn_027ebcd4(void* p) { return false; }

extern "C" bool fn_027ebcdc(void* p) { return false; }

extern "C" bool fn_027ebce4(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_027ebcfc(const void* object) {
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

extern "C" void* fn_027ebd04(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027ebd24(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027ebd2c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d070, data_1048d074, data_10137b90, Token,
                            data_10485ed8, data_10486e88, data_10137b80, Token, data_10485ed0,
                            data_10486d38, data_10137b70);

extern "C" bool fn_027ebd38(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
