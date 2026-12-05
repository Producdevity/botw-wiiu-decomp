#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02563344(void* p) { return false; }

extern "C" bool fn_0256334c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02563358(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02563364(void*) { return false; }

extern "C" bool fn_0256336c(void* p) { return true; }

extern "C" bool fn_02563374(void* p) { return false; }

extern "C" void fn_0256337c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0256338c(const void* object) {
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

extern "C" void* fn_02563394(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025633b4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025633bc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_025633cc(void*) { return true; }

extern "C" bool fn_025633d4(void*) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100e089c[];

extern "C" void* fn_025633dc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_100e089c;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02563440(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02563494(void* p) { return true; }

extern "C" bool fn_02563908(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02563914(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02563920(void*) { return false; }

extern "C" bool fn_02563928(void*) { return false; }

extern "C" bool fn_02563930(void* p) { return true; }

extern "C" bool fn_02563938(void* p) { return false; }

extern "C" bool fn_02563940(void* p) { return false; }

extern "C" bool fn_02563948(void*) { return true; }

extern "C" void fn_02563950(void*) {}

extern "C" int fn_02563960(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

extern "C" void* fn_02563968(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02563988(void*, const void*) { return false; }

extern "C" void fn_02563990(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b804, data_1048b808, data_100e0834, Token,
                            data_10485ed8, data_10486e88, data_100e0824, Token, data_10485ed0,
                            data_10486d38, data_100e0814);

extern "C" bool fn_0256399c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
