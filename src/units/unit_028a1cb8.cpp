#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_101531e4;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_037b7cf0(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_028a19f0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = &data_101531e4;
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

extern "C" bool fn_028a1a84(void* p) { return true; }

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" unsigned char data_101531d4[];

extern "C" void fn_028a1c78(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101531d4;
    }
    fn_030e9aa8(self, (char*)self + 32, &key);
}

extern "C" unsigned data_104ec9fc;

extern "C" float data_104eca00;

extern "C" float data_104eca04;

extern "C" unsigned data_104eca08;

extern "C" const float data_101531dc;

extern "C" const float data_101531e0;

extern "C" void fn_028a1cb8() {
    data_104ec9fc = 0;
    data_104eca00 = data_101531dc;
    data_104eca04 = data_101531e0;
    data_104eca08 = 0x8004efu;
}

extern "C" bool fn_028a1cf8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028a1d04(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028a1d10(void* p) { return false; }

extern "C" bool fn_028a1d18(void* p) { return false; }

extern "C" bool fn_028a1d20(void* p) { return true; }

extern "C" bool fn_028a1d28(void* p) { return false; }

extern "C" bool fn_028a1d30(void* p) { return false; }

extern "C" bool fn_028a1d38(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_028a1d50(const void* object) {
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

extern "C" void* fn_028a1d58(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028a1d78(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028a1d80(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048da68, data_1048da6c, data_101531b8, Token,
                            data_10485ed8, data_10486e88, data_101531a8, Token, data_10485ed0,
                            data_10486d38, data_10153198);

extern "C" bool fn_028a1d8c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
