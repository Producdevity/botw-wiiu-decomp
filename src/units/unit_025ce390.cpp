#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025d15e4(void*, const void*);

extern "C" unsigned char data_100ee59c[];

extern "C" void* fn_025ce250(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(120);
        if (!storage)
            return storage;
    }
    fn_025d15e4(storage, arg);
    *(const void**)((char*)storage + 12) = data_100ee59c;
    return storage;
}

extern "C" void fn_025d176c(void* object, unsigned flags);

extern "C" void fn_025ce2b4(void* object, unsigned flags) {
    teardown::destroy<fn_025d176c, 0, 0>(object, flags);
}

extern "C" int fn_0294bf4c(int handle);

extern "C" int fn_0378db34(void*);

extern "C" void fn_0378dc60(int value, int result);

extern "C" int fn_025ce31c(int* handle, int value) {
    int result = fn_0294bf4c(*handle);
    if (fn_0378db34((void*)result) != 0) {
        fn_0378dc60(value, result);
        return 1;
    }
    return 0;
}

extern "C" bool fn_025ce3e4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025ce3f0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025ce3fc(void*) { return false; }

extern "C" bool fn_025ce404(void*) { return false; }

extern "C" bool fn_025ce40c(void* p) { return true; }

extern "C" bool fn_025ce414(void* p) { return false; }

extern "C" bool fn_025ce41c(void* p) { return false; }

extern "C" bool fn_025ce424(void*) { return true; }

extern "C" void fn_025ce42c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_025ce43c(const void* object) {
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

extern "C" void* fn_025ce444(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025ce464(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025ce46c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048bd94, data_1048bd98, data_100ee584, Pointer,
                            data_1048bd84, data_1048bd88, data_100ee574, Pointer, data_10485ed8,
                            data_10486e88, data_100ee564, Pointer, data_10485ed0, data_10486d38,
                            data_100ee554);

extern "C" bool fn_025ce478(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
