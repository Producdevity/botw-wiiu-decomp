#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char fn_0263b8fc(void* p) {
    return *(unsigned char*)(*(char**)((char*)p + 32) + 0);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100fd5c4[];

extern "C" void* fn_0263b908(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_100fd5c4;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0263b96c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0263b9c0(void*, void*) { return true; }

extern "C" void fn_0263bcbc(void*) {}

extern "C" bool fn_0263be24(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0263be30(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0263be3c(void*) { return false; }

extern "C" bool fn_0263be44(void*) { return false; }

extern "C" bool fn_0263be4c(void* p) { return true; }

extern "C" bool fn_0263be54(void* p) { return false; }

extern "C" bool fn_0263be5c(void* p) { return false; }

extern "C" bool fn_0263be64(void*) { return true; }

extern "C" void fn_0263be6c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0263be7c(const void* object) {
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

extern "C" void* fn_0263be84(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0263bea4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0263beac(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c134, data_1048c138, data_100fd570, Token,
                            data_10485ed8, data_10486e88, data_100fd560, Token, data_10485ed0,
                            data_10486d38, data_100fd550);

extern "C" bool fn_0263beb8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
