#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10133acc[];

extern "C" void* fn_027d6a64(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_10133acc;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_027d6ac8(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_027d6b1c(void*, void*) { return true; }

extern "C" void fn_027d6fc4(void*) {}

extern "C" bool fn_027d712c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027d7138(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027d7144(void*) { return false; }

extern "C" bool fn_027d714c(void*) { return false; }

extern "C" bool fn_027d7154(void* p) { return true; }

extern "C" bool fn_027d715c(void* p) { return false; }

extern "C" bool fn_027d7164(void* p) { return false; }

extern "C" bool fn_027d716c(void*) { return true; }

extern "C" void fn_027d7174(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_027d7184(const void* object) {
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

extern "C" void* fn_027d718c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027d71ac(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027d71b4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048cf14, data_1048cf10, data_10133a74, Token,
                            data_10485ed8, data_10486e88, data_10133a64, Token, data_10485ed0,
                            data_10486d38, data_10133a54);

extern "C" bool fn_027d71c0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
