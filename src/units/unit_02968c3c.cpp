#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1016fa04[];

extern "C" void* fn_02968918(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_1016fa04;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0296897c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_029689d0(void*, void*) { return true; }

extern "C" void fn_02968c34(void*) {}

extern "C" bool fn_02968e64(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02968e70(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02968e7c(void*) { return false; }

extern "C" bool fn_02968e84(void*) { return false; }

extern "C" bool fn_02968e8c(void* p) { return true; }

extern "C" bool fn_02968e94(void* p) { return false; }

extern "C" bool fn_02968e9c(void* p) { return false; }

extern "C" bool fn_02968ea4(void*) { return true; }

extern "C" void fn_02968eac(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02968ebc(const void* object) {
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

extern "C" void* fn_02968ec4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02968ee4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02968eec(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e1c0, data_1048e1c4, data_1016f998, Token,
                            data_10485ed8, data_10486e88, data_1016f988, Token, data_10485ed0,
                            data_10486d38, data_1016f978);

extern "C" bool fn_02968ef8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
