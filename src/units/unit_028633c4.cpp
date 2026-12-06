#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10148dd4[];

extern "C" void* fn_02862d5c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(44);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_10148dd4;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    *(unsigned char*)((char*)storage + 40) = 0;
    *(unsigned char*)((char*)storage + 41) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02862dd4(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02862e28(void* p) { return true; }

extern "C" void fn_02863280() {}

extern "C" unsigned char data_10148da0[];

extern "C" unsigned char data_10148d90[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_02863284(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10148da0;
        fn_030e9b44(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10148d90;
    }
    fn_030e9d18(self, (char*)self + 36, &key);
}

extern "C" void fn_0247e790(int, int, int, int);

extern "C" int fn_033aa78c(void* owner, int value);

namespace {
struct Request {
    int owner;
    char unknown_4[28];
    int* idPtr;
    unsigned char* flagPtr;
    unsigned char enabled;
};
} // namespace

extern "C" void fn_028632f8(void* request) {
    int owner;
    int handle;

    owner = ((Request*)request)->owner;
    handle = fn_033aa78c((void*)(owner), 0);
    if ((handle != 0) && ((int)((Request*)request)->enabled != 0)) {
        fn_0247e790(owner, *((Request*)request)->idPtr, handle, *((Request*)request)->flagPtr);
    }
}

extern "C" void fn_0348799c(void*);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" int data_10148db0;

namespace {
struct Owner {
    char unknown_0[0xF4];
    void* child;
};
} // namespace

extern "C" void fn_02863374(void** object) {
    void* child = ((Owner*)*object)->child;
    if (child != 0) {
        fn_0348799c(child);
    }
    fn_037b8284(object, &data_10148db0, 0);
}

extern "C" bool fn_028635d8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028635e4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028635f0(void* p) { return false; }

extern "C" bool fn_028635f8(void* p) { return false; }

extern "C" bool fn_02863600(void* p) { return true; }

extern "C" bool fn_02863608(void* p) { return false; }

extern "C" bool fn_02863610(void* p) { return false; }

extern "C" bool fn_02863618(void* p) { return true; }

extern "C" unsigned fn_02863630(void* p) { return *(unsigned*)((char*)p + 24); }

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

extern "C" void* fn_02863638(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02863658(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d718, data_1048d71c, data_10148d6c, Token,
                            data_10485ed8, data_10486e88, data_10148d5c, Token, data_10485ed0,
                            data_10486d38, data_10148d4c);

extern "C" bool fn_0286366c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
