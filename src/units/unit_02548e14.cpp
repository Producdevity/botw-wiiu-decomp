#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025479d4(void*, const void*);

extern "C" unsigned char data_100dba84[];

extern "C" void* fn_02548bc4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(148);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_025479d4(storage, a);
    *(const void**)((char*)storage + 12) = data_100dba84;
    *(unsigned*)((char*)storage + 140) = 0;
    *(unsigned*)((char*)storage + 144) = 0;
    return storage;
}

extern "C" void fn_02547afc(void* object, unsigned flags);

extern "C" void fn_02548c34(void* object, unsigned flags) {
    teardown::destroy<fn_02547afc, 0, 0>(object, flags);
}

extern "C" unsigned char data_100dba44[];

extern "C" unsigned char data_100dba5c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_025482bc(void*);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_02548c98(void* self) {
    SafeString key;
    if (true) {
        fn_025482bc(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100dba44;
        fn_030e9d18(self, (char*)self + 140, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100dba5c;
    }
    fn_030e9d18(self, (char*)self + 144, &key);
}

extern "C" bool fn_02548e68(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02548e74(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02548e80(void*) { return false; }

extern "C" bool fn_02548e88(void*) { return false; }

extern "C" bool fn_02548e90(void* p) { return true; }

extern "C" bool fn_02548e98(void* p) { return false; }

extern "C" bool fn_02548ea0(void* p) { return false; }

extern "C" bool fn_02548ea8(void*) { return true; }

extern "C" void fn_02548eb0(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02548ec0(const void* object) {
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

extern "C" void* fn_02548ec8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02548ee8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02548ef0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b864, data_1048b860, data_100dba34, Pointer,
                            data_1048b85c, data_1048b858, data_100dba24, Pointer, data_10485ed8,
                            data_10486e88, data_100dba14, Pointer, data_10485ed0, data_10486d38,
                            data_100dba04);

extern "C" bool fn_02548efc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
