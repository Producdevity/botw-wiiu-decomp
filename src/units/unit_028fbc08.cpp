#include "botw/teardown.h"
#include "botw/descriptor_predicate.h"
#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025e6eb4(void*, const void*);

extern "C" unsigned char data_1015e8a8[];

extern "C" void* fn_028fb9ac(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(304);
        if (!storage)
            return storage;
    }
    fn_025e6eb4(storage, arg);
    *(const void**)((char*)storage + 12) = data_1015e8a8;
    return storage;
}

extern "C" void fn_025e7324(void* object, unsigned flags);

extern "C" void fn_028fba10(void* object, unsigned flags) {
    teardown::destroy<fn_025e7324, 0, 0>(object, flags);
}

typedef unsigned char u8;

typedef int s32;

extern "C" void fn_025e754c(void*, void*);

extern "C" u8 fn_03399fdc(void*);

extern "C" void fn_0348e0e0(void*, void*);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" s32 data_1015e86c;

namespace {
typedef s32 (*QueryFn)(void*);

struct Owner {
    char padding_0[0xF4];
    void* component;
};

struct Object {
    Owner* owner;
    char padding_4[8];
    void* const* vtable;
};
} // namespace

extern "C" void fn_028fba68(void* object, void* argument) {
    if ((fn_03399fdc(((Object*)object)->owner) != 0) &&
        (((QueryFn)((Object*)object)->vtable[71])(object) == 0)) {
        fn_037b8284(object, &data_1015e86c, 0);
        return;
    }
    void* component = ((Object*)object)->owner->component;
    if (component != 0) {
        fn_0348e0e0(component, 0);
    }
    fn_025e754c(object, argument);
}

extern "C" bool fn_028fbc5c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028fbc68(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028fbc74(void*) { return false; }

extern "C" bool fn_028fbc7c(void*) { return false; }

extern "C" bool fn_028fbc84(void* p) { return true; }

extern "C" bool fn_028fbc8c(void* p) { return false; }

extern "C" bool fn_028fbc94(void*) { return true; }

extern "C" void fn_028fbc9c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_028fbcac(const void* object) {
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

extern "C" void* fn_028fbcb4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028fbcd4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028fbcdc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" char data_1015e858[];

extern "C" char data_10263910[];

extern "C" bool fn_028fbce8(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_1015e858;
    return fn_037b82e8(receiver, &descriptor);
}

extern "C" char data_1015e808[];

extern "C" bool fn_028fbd94(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_1015e808;
    return fn_037b82e8(receiver, &descriptor);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048dc74, data_1048dc78, data_1015e848, Pointer,
                            data_104892c8, data_1048b1fc, data_1015e838, Pointer, data_10485ed8,
                            data_10486e88, data_1015e828, Pointer, data_10485ed0, data_10486d38,
                            data_1015e818);

extern "C" bool fn_028fbe50(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
