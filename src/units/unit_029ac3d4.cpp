#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_026a7e70(void*, const void*);

extern "C" unsigned char data_1017837c[];

extern "C" void* fn_029ac18c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(108);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_026a7e70(storage, a);
    *(const void**)((char*)storage + 12) = data_1017837c;
    *(unsigned char*)((char*)storage + 100) = 1;
    *(unsigned*)((char*)storage + 104) = 0;
    return storage;
}

extern "C" void fn_026a7f3c(void* object, unsigned flags);

extern "C" void fn_029ac200(void* object, unsigned flags) {
    teardown::destroy<fn_026a7f3c, 0, 0>(object, flags);
}

namespace {
struct Object {
    char padding_0[0x64];
    signed char value_64;
    char padding_65[3];
    int value_68;
};
} // namespace

extern "C" void fn_026a801c(void*, void*);

extern "C" int fn_0307cf5c(void*, void*);

extern "C" void fn_029ac258(void* object, void* other) {
    ((Object*)object)->value_64 = fn_0307cf5c(object, other);
    ((Object*)object)->value_68 = 0x1E;
    fn_026a801c(object, other);
}

extern "C" void fn_026a82ac(void*);

extern "C" void fn_0370d910(void*, void*, void*, int);

namespace {
struct Target {
    char padding_0[0x394];
    void* node;
};
struct Holder {
    Target* target;
};
} // namespace

extern "C" void fn_029ac2f8(void** object) {
    void* node;

    fn_026a82ac(object);
    node = ((Holder*)object)->target->node;
    if (node != 0) {
        fn_0370d910(node, 0, 0, 0);
    }
}

extern "C" bool fn_029ac5e8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_029ac5f4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_029ac600(void*) { return false; }

extern "C" bool fn_029ac608(void*) { return false; }

extern "C" bool fn_029ac610(void* p) { return true; }

extern "C" bool fn_029ac618(void* p) { return false; }

extern "C" bool fn_029ac620(void*) { return true; }

extern "C" void fn_029ac628(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_029ac638(const void* object) {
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

extern "C" void* fn_029ac640(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_029ac660(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_029ac668(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048e3d8, data_1048e3dc, data_10178358, Pointer,
                            data_1048c1b0, data_1048c1b4, data_10178348, Pointer, data_10485ed8,
                            data_10486e88, data_10178338, Pointer, data_10485ed0, data_10486d38,
                            data_10178328);

extern "C" bool fn_029ac674(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
