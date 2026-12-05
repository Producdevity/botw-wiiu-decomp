#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10160498[];

extern "C" void* fn_0290470c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_10160498;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02904770(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_029047c4(void*, void*) { return true; }

extern "C" void fn_02904d20(void*) {}

extern "C" bool fn_02904d7c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02904d88(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02904d94(void*) { return false; }

extern "C" bool fn_02904d9c(void*) { return false; }

extern "C" bool fn_02904da4(void* p) { return true; }

extern "C" bool fn_02904dac(void* p) { return false; }

extern "C" bool fn_02904db4(void* p) { return false; }

extern "C" bool fn_02904dbc(void*) { return true; }

extern "C" void fn_02904dc4(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02904dd4(const void* object) {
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

extern "C" void* fn_02904ddc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02904dfc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02904e04(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048dcec, data_1048dcf0, data_10160424, Token,
                            data_10485ed8, data_10486e88, data_10160414, Token, data_10485ed0,
                            data_10486d38, data_10160404);

extern "C" bool fn_02904e10(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
