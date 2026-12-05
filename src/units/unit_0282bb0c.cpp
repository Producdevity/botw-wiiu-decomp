#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02898410(void*, const void*);

extern "C" unsigned char data_10140098[];

extern "C" void* fn_0282b958(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(44);
        if (!storage)
            return storage;
    }
    fn_02898410(storage, arg);
    *(const void**)((char*)storage + 12) = data_10140098;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0282b9bc(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0282ba10(void*, void*) { return true; }

namespace {
struct Object {
    void* owner;
};
} // namespace

extern "C" void* fn_037966a8(void* context);

extern "C" void fn_0344bacc(void* context, const unsigned* mode);

extern "C" void fn_0282bacc(void* context) {
    void* state = fn_037966a8(static_cast<Object*>(context)->owner);
    if (state) {
        unsigned mode = 8;
        fn_0344bacc(state, &mode);
    }
}

extern "C" unsigned data_104e8664;

extern "C" float data_104e8668;

extern "C" float data_104e866c;

extern "C" unsigned data_104e8670;

extern "C" const float data_10140090;

extern "C" const float data_10140094;

extern "C" void fn_0282bb0c() {
    data_104e8664 = 0;
    data_104e8668 = data_10140090;
    data_104e866c = data_10140094;
    data_104e8670 = 0x8004efu;
}

extern "C" bool fn_0282bb4c(void*) { return false; }

extern "C" bool fn_0282bb54(void*) { return false; }

extern "C" bool fn_0282bb5c(void* p) { return true; }

extern "C" bool fn_0282bb64(void* p) { return false; }

extern "C" bool fn_0282bb6c(void* p) { return false; }

extern "C" bool fn_0282bb74(void*) { return true; }

extern "C" void fn_0282bb7c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0282bb80(const void* object) {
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

extern "C" void* fn_0282bb88(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0282bba8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0282bbb0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0282bca8(void* p) { return false; }

extern "C" bool fn_0282bcb0(void* p) { return false; }

extern "C" bool fn_0282bcb8(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d418, data_1048d41c, data_10140074, Pointer,
                            data_1048b1b4, data_1048b1b8, data_10140064, Pointer, data_10485ed8,
                            data_10486e88, data_10140054, Pointer, data_10485ed0, data_10486d38,
                            data_10140044);

extern "C" bool fn_0282bcc0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
