#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02606964(void*, const void*);

extern "C" unsigned char data_100f573c[];

extern "C" void* fn_02607744(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(56);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02606964(storage, a);
    *(const void**)((char*)storage + 12) = data_100f573c;
    *(unsigned*)((char*)storage + 52) = 0;
    return storage;
}

extern "C" void fn_02606a00(void* object, unsigned flags);

extern "C" void fn_026077b0(void* object, unsigned flags) {
    teardown::destroy<fn_02606a00, 0, 0>(object, flags);
}

typedef int s32;

struct EscapeFromTargetFront;

extern "C" void fn_02607194(EscapeFromTargetFront*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_100f5724;

extern "C" void fn_02607814(void* object) {
    struct {
        const void* string;
        const void* vtable;
    } name;

    fn_02607194((EscapeFromTargetFront*)object);
    name.vtable = &data_10263910;
    name.string = &data_100f5724;
    fn_030e9b44(object, (char*)object + 0x34, &name.string);
}

extern "C" unsigned data_104d63e4;

extern "C" float data_104d63e8;

extern "C" float data_104d63ec;

extern "C" unsigned data_104d63f0;

extern "C" const float data_100f5734;

extern "C" const float data_100f5738;

extern "C" void fn_026078d0() {
    data_104d63e4 = 0;
    data_104d63e8 = data_100f5734;
    data_104d63ec = data_100f5738;
    data_104d63f0 = 0x8004efu;
}

extern "C" bool fn_02607910(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0260791c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02607928(void*) { return false; }

extern "C" bool fn_02607930(void*) { return false; }

extern "C" bool fn_02607938(void* p) { return true; }

extern "C" bool fn_02607940(void* p) { return false; }

extern "C" bool fn_02607948(void* p) { return false; }

extern "C" bool fn_02607950(void*) { return true; }

extern "C" void fn_02607958(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02607968(const void* object) {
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

extern "C" void* fn_02607970(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02607990(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02607998(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048bf1c, data_1048bf20, data_100f5714, Pointer,
                            data_1048bf18, data_1048bf14, data_100f5704, Pointer, data_10485ed8,
                            data_10486e88, data_100f56f4, Pointer, data_10485ed0, data_10486d38,
                            data_100f56e4);

extern "C" bool fn_026079a4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
