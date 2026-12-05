#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1016d894[];

extern "C" void* fn_0295b644(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_1016d894;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0295b6b0(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0295b704(void*, void*) { return true; }

extern "C" void fn_0295b89c(void*) {}

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" unsigned char data_1016d874[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0295b8a0(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1016d874;
    }
    fn_030ea284(self, (char*)self + 32, &key);
}

extern "C" unsigned data_104f3140;

extern "C" float data_104f3144;

extern "C" float data_104f3148;

extern "C" unsigned data_104f314c;

extern "C" const float data_1016d88c;

extern "C" const float data_1016d890;

extern "C" void fn_0295b8e0() {
    data_104f3140 = 0;
    data_104f3144 = data_1016d88c;
    data_104f3148 = data_1016d890;
    data_104f314c = 0x8004efu;
}

extern "C" bool fn_0295b920(void*) { return false; }

extern "C" bool fn_0295b928(void*) { return false; }

extern "C" bool fn_0295b930(void* p) { return true; }

extern "C" bool fn_0295b938(void* p) { return false; }

extern "C" bool fn_0295b940(void* p) { return false; }

extern "C" bool fn_0295b948(void*) { return true; }

extern "C" void fn_0295b950(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0295b960(const void* object) {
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

extern "C" void* fn_0295b968(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0295b988(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0295b990(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e130, data_1048e134, data_1016d808, Token,
                            data_10485ed8, data_10486e88, data_1016d7f8, Token, data_10485ed0,
                            data_10486d38, data_1016d7e8);

extern "C" bool fn_0295b99c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
