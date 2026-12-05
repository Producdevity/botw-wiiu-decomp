#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02746438(void* p) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_027449a4(void*, const void*);

extern "C" unsigned char data_10122a90[];

extern "C" void* fn_02746440(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(72);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_027449a4(storage, a);
    *(const void**)((char*)storage + 12) = data_10122a90;
    *(unsigned*)((char*)storage + 64) = 0;
    *(unsigned*)((char*)storage + 68) = 0;
    return storage;
}

extern "C" void fn_02744a64(void* object, unsigned flags);

extern "C" void fn_027464b0(void* object, unsigned flags) {
    teardown::destroy<fn_02744a64, 0, 0>(object, flags);
}

extern "C" unsigned char data_10122a6c[];

extern "C" unsigned char data_10122a78[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02745a48(void*);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02746e90(void* self) {
    SafeString key;
    if (true) {
        fn_02745a48(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10122a6c;
        fn_030e9b44(self, (char*)self + 64, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10122a78;
    }
    fn_030e9be0(self, (char*)self + 68, &key);
}

extern "C" bool fn_0274706c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02747078(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02747084(void*) { return false; }

extern "C" bool fn_0274708c(void*) { return false; }

extern "C" bool fn_02747094(void* p) { return true; }

extern "C" bool fn_0274709c(void* p) { return false; }

extern "C" bool fn_027470a4(void* p) { return false; }

extern "C" bool fn_027470ac(void*) { return true; }

extern "C" void fn_027470b4(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_027470c4(const void* object) {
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

extern "C" void* fn_027470cc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027470ec(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027470f4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048cb0c, data_1048cb10, data_101229dc, Pointer,
                            data_1048cb08, data_1048cb04, data_101229cc, Pointer, data_10485ed8,
                            data_10486e88, data_101229bc, Pointer, data_10485ed0, data_10486d38,
                            data_101229ac);

extern "C" bool fn_02747100(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
