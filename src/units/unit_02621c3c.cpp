#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025cf150(void*, const void*);

extern "C" unsigned char data_100f944c[];

extern "C" void* fn_0262177c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(48);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_025cf150(storage, a);
    *(const void**)((char*)storage + 12) = data_100f944c;
    *(unsigned*)((char*)storage + 40) = 0;
    *(unsigned*)((char*)storage + 44) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_026217ec(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02621840(void*, void*) { return true; }

extern "C" unsigned char data_100f9428[];

extern "C" unsigned char data_100f9418[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_025cf6b0(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_02621854(void* self) {
    SafeString key;
    if (true) {
        fn_025cf6b0(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100f9428;
        fn_030e9be0(self, (char*)self + 40, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100f9418;
    }
    fn_030e9d18(self, (char*)self + 44, &key);
}

extern "C" bool fn_02621c90(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02621c9c(void*) { return false; }

extern "C" bool fn_02621ca4(void*) { return false; }

extern "C" bool fn_02621cac(void* p) { return true; }

extern "C" bool fn_02621cb4(void* p) { return false; }

extern "C" bool fn_02621cbc(void* p) { return false; }

extern "C" bool fn_02621cc4(void*) { return true; }

extern "C" void fn_02621ccc(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02621cdc(const void* object) {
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

extern "C" void* fn_02621ce4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02621d04(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02621d0c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c028, data_1048c024, data_100f9408, Pointer,
                            data_1048bda4, data_1048bda8, data_100f93f8, Pointer, data_10485ed8,
                            data_10486e88, data_100f93e8, Pointer, data_10485ed0, data_10486d38,
                            data_100f93d8);

extern "C" bool fn_02621dc0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
