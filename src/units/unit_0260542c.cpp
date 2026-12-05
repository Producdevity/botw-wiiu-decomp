#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025e95d4(void*, const void*);

extern "C" unsigned char data_100f50e0[];

extern "C" void* fn_02604f6c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(1480);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_025e95d4(storage, a);
    *(const void**)((char*)storage + 12) = data_100f50e0;
    *(unsigned char*)((char*)storage + 1476) = 0;
    return storage;
}

extern "C" void fn_025e9764(void* object, unsigned flags);

extern "C" void fn_02604fd8(void* object, unsigned flags) {
    teardown::destroy<fn_025e9764, 0, 0>(object, flags);
}

extern "C" bool fn_0260565c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02605668(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02605674(void*) { return false; }

extern "C" bool fn_0260567c(void*) { return false; }

extern "C" bool fn_02605684(void* p) { return true; }

extern "C" bool fn_0260568c(void* p) { return false; }

extern "C" bool fn_02605694(void* p) { return false; }

extern "C" bool fn_0260569c(void*) { return true; }

extern "C" void fn_026056a4(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_026056b4(const void* object) {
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

extern "C" void* fn_026056bc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026056dc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026056e4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048bf04, data_1048bf08, data_100f5064, Pointer,
                            data_1048be28, data_1048be24, data_100f5054, Pointer, data_1048bc40,
                            data_1048bc44, data_100f5034, Token, data_10485ed8, data_10486e88,
                            data_100f5024, Token, data_10485ed0, data_10486d38, data_100f5014);

extern "C" bool fn_026056f4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
