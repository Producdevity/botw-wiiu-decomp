#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10107250[];

extern "C" void* fn_0267aba8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_10107250;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0267ac0c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" int fn_0267ac60() { return 1; }

extern "C" void fn_0267ac68() {}

extern "C" void fn_0267ac6c() {}

extern "C" void fn_0267ac70() {}

extern "C" void fn_0267ac74() {}

extern "C" bool fn_0267b03c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0267b048(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0267b054(void* p) { return false; }

extern "C" bool fn_0267b05c(void* p) { return false; }

extern "C" bool fn_0267b064(void* p) { return true; }

extern "C" bool fn_0267b06c(void* p) { return false; }

extern "C" bool fn_0267b074(void* p) { return false; }

extern "C" bool fn_0267b07c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0267b094(const void* object) {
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

extern "C" void* fn_0267b09c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0267b0bc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0267b0c4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c358, data_1048c354, data_101071fc, Token,
                            data_10485ed8, data_10486e88, data_101071ec, Token, data_10485ed0,
                            data_10486d38, data_101071dc);

extern "C" bool fn_0267b0d0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
