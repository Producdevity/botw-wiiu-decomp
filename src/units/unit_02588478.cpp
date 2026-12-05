#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02589a64(void*, const void*);

extern "C" unsigned char data_100e5dec[];

extern "C" void* fn_025880fc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(48);
        if (!storage)
            return storage;
    }
    fn_02589a64(storage, arg);
    *(const void**)((char*)storage + 12) = data_100e5dec;
    return storage;
}

extern "C" void fn_02589ae8(void* object, unsigned flags);

extern "C" void fn_02588160(void* object, unsigned flags) {
    teardown::destroy<fn_02589ae8, 0, 0>(object, flags);
}

extern "C" const float data_100e5dcc;

extern "C" void fn_0258825c(void* p) {
    *(unsigned*)((char*)p + 40) = 0;
    *(float*)((char*)p + 36) = data_100e5dcc;
}

extern "C" bool fn_0258868c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02588698(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025886a4(void*) { return false; }

extern "C" bool fn_025886ac(void*) { return false; }

extern "C" bool fn_025886b4(void* p) { return true; }

extern "C" bool fn_025886bc(void* p) { return false; }

extern "C" bool fn_025886c4(void* p) { return false; }

extern "C" bool fn_025886cc(void*) { return true; }

extern "C" void fn_025886d4(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_025886e4(const void* object) {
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

extern "C" void* fn_025886ec(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0258870c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02588714(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02588720(void* p) {
    return *(unsigned*)((char*)p + 44) == *(unsigned*)((char*)p + 40);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048bb80, data_1048bb84, data_100e5dbc, Pointer,
                            data_1048bb78, data_1048bb7c, data_100e5dac, Pointer, data_10485ed8,
                            data_10486e88, data_100e5d9c, Pointer, data_10485ed0, data_10486d38,
                            data_100e5d8c);

extern "C" bool fn_02588738(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
