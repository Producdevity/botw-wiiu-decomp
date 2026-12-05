#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100d7d94[];

extern "C" void* fn_02532eec(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_100d7d94;
    *(unsigned char*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02532f58(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02532fac(void*, void*) { return true; }

extern "C" void fn_02533394(void*) {}

extern "C" bool fn_025335c4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025335d0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025335dc(void*) { return false; }

extern "C" bool fn_025335e4(void*) { return false; }

extern "C" bool fn_025335ec(void* p) { return true; }

extern "C" bool fn_025335f4(void* p) { return false; }

extern "C" bool fn_025335fc(void* p) { return false; }

extern "C" bool fn_02533604(void*) { return true; }

extern "C" void fn_0253360c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0253361c(const void* object) {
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

extern "C" void* fn_02533624(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02533644(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0253364c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b724, data_1048b728, data_100d7cf8, Token,
                            data_10485ed8, data_10486e88, data_100d7ce8, Token, data_10485ed0,
                            data_10486d38, data_100d7cd8);

extern "C" bool fn_02533658(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
