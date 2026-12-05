#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1011c7e0[];

extern "C" void* fn_02719f74(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_1011c7e0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02719fd8(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0271a02c(void*, void*) { return true; }

extern "C" void fn_0271a178(void*) {}

extern "C" bool fn_0271a56c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0271a578(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0271a584(void*) { return false; }

extern "C" bool fn_0271a58c(void*) { return false; }

extern "C" bool fn_0271a594(void* p) { return true; }

extern "C" bool fn_0271a59c(void* p) { return false; }

extern "C" bool fn_0271a5a4(void* p) { return false; }

extern "C" bool fn_0271a5ac(void*) { return true; }

extern "C" void fn_0271a5b4(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0271a5c4(const void* object) {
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

extern "C" void* fn_0271a5cc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0271a5ec(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0271a5f4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c8ac, data_1048c8b0, data_1011c764, Token,
                            data_10485ed8, data_10486e88, data_1011c754, Token, data_10485ed0,
                            data_10486d38, data_1011c744);

extern "C" bool fn_0271a600(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
