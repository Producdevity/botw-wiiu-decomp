#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10170cf0[];

extern "C" void* fn_0296f5ac(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_10170cf0;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0296f61c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0296f670(void*, void*) { return true; }

extern "C" void fn_0296f76c(void*) {}

extern "C" unsigned char data_10170cd8[];

extern "C" unsigned char data_10170cc0[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_030ea23c(void*, void*, void*);

extern "C" void fn_0296f770(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10170cd8;
        fn_030e9d18(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10170cc0;
    }
    fn_030ea23c(self, (char*)self + 36, &key);
}

extern "C" unsigned data_104f3c94;

extern "C" float data_104f3c98;

extern "C" float data_104f3c9c;

extern "C" unsigned data_104f3ca0;

extern "C" const float data_10170ce8;

extern "C" const float data_10170cec;

extern "C" void fn_0296f7e4() {
    data_104f3c94 = 0;
    data_104f3c98 = data_10170ce8;
    data_104f3c9c = data_10170cec;
    data_104f3ca0 = 0x8004efu;
}

extern "C" bool fn_0296f824(void*) { return false; }

extern "C" bool fn_0296f82c(void*) { return false; }

extern "C" bool fn_0296f834(void* p) { return true; }

extern "C" bool fn_0296f83c(void* p) { return false; }

extern "C" bool fn_0296f844(void* p) { return false; }

extern "C" bool fn_0296f84c(void*) { return true; }

extern "C" void fn_0296f854(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0296f864(const void* object) {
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

extern "C" void* fn_0296f86c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0296f88c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0296f894(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e234, data_1048e238, data_10170c70, Token,
                            data_10485ed8, data_10486e88, data_10170c60, Token, data_10485ed0,
                            data_10486d38, data_10170c50);

extern "C" bool fn_0296f8a0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
