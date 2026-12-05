#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1010c388[];

extern "C" void* fn_0269f6f0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_1010c388;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0269f75c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" void fn_0269f8a0(void*) {}

extern "C" void fn_030ea23c(void*, void*, void*);

extern "C" unsigned char data_1010c364[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0269f8a4(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1010c364;
    }
    fn_030ea23c(self, (char*)self + 32, &key);
}

extern "C" unsigned data_104dcf5c;

extern "C" float data_104dcf60;

extern "C" float data_104dcf64;

extern "C" unsigned data_104dcf68;

extern "C" const float data_1010c380;

extern "C" const float data_1010c384;

extern "C" void fn_0269f8e4() {
    data_104dcf5c = 0;
    data_104dcf60 = data_1010c380;
    data_104dcf64 = data_1010c384;
    data_104dcf68 = 0x8004efu;
}

extern "C" bool fn_0269f924(void*) { return false; }

extern "C" bool fn_0269f92c(void*) { return false; }

extern "C" bool fn_0269f934(void* p) { return true; }

extern "C" bool fn_0269f93c(void*, void*) { return true; }

extern "C" bool fn_0269f944(void* p) { return false; }

extern "C" bool fn_0269f94c(void* p) { return false; }

extern "C" bool fn_0269f954(void*) { return true; }

extern "C" void fn_0269f95c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0269f96c(const void* object) {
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

extern "C" void* fn_0269f974(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0269f994(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0269f99c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c4f4, data_1048c4f8, data_1010c33c, Token,
                            data_10485ed8, data_10486e88, data_1010c32c, Token, data_10485ed0,
                            data_10486d38, data_1010c31c);

extern "C" bool fn_0269f9a8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
