#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1014aae4[];

extern "C" void* fn_02872c30(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_1014aae4;
    *(unsigned char*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02872c9c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02872cf0(void*, void*) { return true; }

extern "C" void fn_02872da8(void*) {}

extern "C" unsigned data_104ea970;

extern "C" float data_104ea974;

extern "C" float data_104ea978;

extern "C" unsigned data_104ea97c;

extern "C" const float data_1014aadc;

extern "C" const float data_1014aae0;

extern "C" void fn_02872db0() {
    data_104ea970 = 0;
    data_104ea974 = data_1014aadc;
    data_104ea978 = data_1014aae0;
    data_104ea97c = 0x8004efu;
}

extern "C" bool fn_02872df0(void*) { return false; }

extern "C" bool fn_02872df8(void*) { return false; }

extern "C" bool fn_02872e00(void* p) { return true; }

extern "C" bool fn_02872e08(void* p) { return false; }

extern "C" bool fn_02872e10(void* p) { return false; }

extern "C" bool fn_02872e18(void*) { return true; }

extern "C" void fn_02872e20(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02872e30(const void* object) {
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

extern "C" void* fn_02872e38(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02872e58(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02872e60(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d7b8, data_1048d7bc, data_1014aaac, Token,
                            data_10485ed8, data_10486e88, data_1014aa9c, Token, data_10485ed0,
                            data_10486d38, data_1014aa8c);

extern "C" bool fn_02872e6c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
