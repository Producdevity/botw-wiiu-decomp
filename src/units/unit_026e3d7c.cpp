#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025c19fc(void*, const void*);

extern "C" unsigned char data_101168c8[];

extern "C" void* fn_026e39f4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(676);
        if (!storage)
            return storage;
    }
    fn_025c19fc(storage, arg);
    *(const void**)((char*)storage + 12) = data_101168c8;
    return storage;
}

extern "C" void fn_025c21d0(void* object, unsigned flags);

extern "C" void fn_026e3a58(void* object, unsigned flags) {
    teardown::destroy<fn_025c21d0, 0, 0>(object, flags);
}

extern "C" int fn_0294f588(int);

extern "C" int fn_0378db34(void*);

namespace {
struct Vtable {
    unsigned char padding_0[0x174];
    int (*handle)(void*, int, void*);
};

struct Object {
    int id;
    unsigned char padding_4[8];
    Vtable* vtable;
};
} // namespace

extern "C" int fn_026e3ac0(void* object, int command, void* message, int force) {
    if ((force == 0 && fn_0294f588(static_cast<Object*>(object)->id) != 0) ||
        (fn_0378db34(message) != 0 &&
         static_cast<Object*>(object)->vtable->handle(object, command, message) == 0)) {
        return 1;
    }
    return 0;
}

extern "C" bool fn_026e3dd0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026e3ddc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026e3de8(void*) { return false; }

extern "C" bool fn_026e3df0(void*) { return false; }

extern "C" bool fn_026e3df8(void* p) { return true; }

extern "C" bool fn_026e3e00(void* p) { return false; }

extern "C" bool fn_026e3e08(void*) { return true; }

extern "C" void fn_026e3e10(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_026e3e20(const void* object) {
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

extern "C" void* fn_026e3e28(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026e3e48(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026e3e50(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_026e3e5c(void* p) { return true; }

extern "C" int fn_026e3e64(void* p) { return 9; }

extern "C" bool fn_026e3e6c(void* p) { return false; }

extern "C" bool fn_026e3e78(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c78c, data_1048c790, data_101168b0, Pointer,
                            data_1048b490, data_1048b494, data_10116890, Pointer, data_10485ed8,
                            data_10486e88, data_10116880, Pointer, data_10485ed0, data_10486d38,
                            data_10116870);

extern "C" bool fn_026e3e80(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
