#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_025390e0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02539134(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100d8d00[];

extern "C" void* fn_02539174(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_100d8d00;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_025391e4(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02539238(void*, void*) { return true; }

extern "C" void fn_025392e8(void*) {}

extern "C" unsigned char data_100d8ce0[];

extern "C" unsigned char data_100d8cec[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030e9ff4(void*, void*, const SafeString*);

extern "C" void fn_030ea03c(void*, void*, void*);

extern "C" void fn_025392ec(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100d8ce0;
        fn_030e9ff4(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100d8cec;
    }
    fn_030ea03c(self, (char*)self + 36, &key);
}

extern "C" unsigned data_104cfb80;

extern "C" float data_104cfb84;

extern "C" float data_104cfb88;

extern "C" unsigned data_104cfb8c;

extern "C" const float data_100d8cf8;

extern "C" const float data_100d8cfc;

extern "C" void fn_02539360() {
    data_104cfb80 = 0;
    data_104cfb84 = data_100d8cf8;
    data_104cfb88 = data_100d8cfc;
    data_104cfb8c = 0x8004efu;
}

extern "C" bool fn_025393a0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025393ac(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025393b8(void*) { return false; }

extern "C" bool fn_025393c0(void*) { return false; }

extern "C" bool fn_025393c8(void* p) { return true; }

extern "C" bool fn_025393d0(void* p) { return false; }

extern "C" bool fn_025393d8(void* p) { return false; }

extern "C" bool fn_025393e0(void*) { return true; }

extern "C" void fn_025393e8(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_025393f8(const void* object) {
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

extern "C" void* fn_02539400(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02539420(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02539428(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b768, data_1048b76c, data_100d8cd0, Token,
                            data_10485ed8, data_10486e88, data_100d8cc0, Token, data_10485ed0,
                            data_10486d38, data_100d8cb0);

extern "C" bool fn_02539434(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
