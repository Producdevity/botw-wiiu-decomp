#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_0255e908(void* storage) {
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

extern "C" unsigned char data_100df538[];

extern "C" void* fn_0255e948(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_100df538;
    return storage;
}

extern "C" bool fn_0255e9ac(void*, void*) { return true; }

extern "C" void fn_0255eae8(void*) {}

extern "C" bool fn_0255ecb4(void*) { return false; }

extern "C" bool fn_0255ecbc(void*) { return false; }

extern "C" bool fn_0255ecc4(void* p) { return true; }

extern "C" bool fn_0255eccc(void* p) { return false; }

extern "C" bool fn_0255ecd4(void* p) { return false; }

extern "C" bool fn_0255ecdc(void*) { return true; }

extern "C" void fn_0255ece4(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0255ecf4(const void* object) {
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

extern "C" void* fn_0255ecfc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0255ed1c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0255ed24(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b954, data_1048b958, data_100df4f4, Token,
                            data_10485ed8, data_10486e88, data_100df4e4, Token, data_10485ed0,
                            data_10486d38, data_100df4d4);

extern "C" bool fn_0255ed30(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
