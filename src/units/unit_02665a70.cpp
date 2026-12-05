#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02665644(void* p) { return false; }

extern "C" bool fn_0266564c(void* p) { return false; }

extern "C" int data_10103f50;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_037b7cf0(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02665654(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = &data_10103f50;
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

extern "C" void fn_026656e8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_0266573c(void* p) { return true; }

extern "C" void fn_030e9fac(void*, void*, void*);

extern "C" unsigned char data_10103f38[];

extern "C" void fn_02665a30(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10103f38;
    }
    fn_030e9fac(self, (char*)self + 32, &key);
}

extern "C" unsigned data_104da5cc;

extern "C" float data_104da5d0;

extern "C" float data_104da5d4;

extern "C" unsigned data_104da5d8;

extern "C" const float data_10103f48;

extern "C" const float data_10103f4c;

extern "C" void fn_02665a70() {
    data_104da5cc = 0;
    data_104da5d0 = data_10103f48;
    data_104da5d4 = data_10103f4c;
    data_104da5d8 = 0x8004efu;
}

extern "C" bool fn_02665ab0(void* p) { return false; }

extern "C" bool fn_02665ab8(void* p) { return false; }

extern "C" bool fn_02665ac0(void* p) { return true; }

extern "C" bool fn_02665ac8(void* p) { return false; }

extern "C" bool fn_02665ad0(void* p) { return false; }

extern "C" bool fn_02665ad8(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02665af0(const void* object) {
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

extern "C" void* fn_02665af8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02665b18(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02665b20(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c2dc, data_1048c2e0, data_10103eb8, Token,
                            data_10485ed8, data_10486e88, data_10103ea8, Token, data_10485ed0,
                            data_10486d38, data_10103e98);

extern "C" bool fn_02665b2c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
