#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_025f6798(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

typedef unsigned char u8;

typedef int s32;

extern "C" bool fn_0370e3bc(void*, int, int);

namespace {
struct Owner {
    char unknown_0[0x394];
    void* component;
};
struct Object {
    Owner* owner;
    char unknown_4[0x20];
    s32* key;
};
} // namespace

extern "C" u8 fn_025f67ec(void* object) {
    void* component;
    s32 result;

    component = static_cast<Object*>(object)->owner->component;
    result = 0;
    if (component != 0 && fn_0370e3bc(component, *static_cast<Object*>(object)->key, 0) != 0) {
        result = 1;
    }
    return result;
}

extern "C" void fn_025f6f44(void*, void*);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" int data_100f2cb8;

extern "C" void fn_025f7418(void* object) {
    fn_025f6f44(object, (char*)object + 0x38);
    fn_037b8284(object, &data_100f2cb8, 0);
}

extern "C" void fn_025f7144(void* context);

extern "C" void fn_025f778c(void* context);

extern "C" void fn_025f77f4(void* context) {
    __schedule_barrier();
    fn_025f7144(context);
    fn_025f778c(context);
}

extern "C" bool fn_025f7a50(void* p) { return false; }

extern "C" bool fn_025f7a58(void* p) { return false; }

extern "C" bool fn_025f7a60(void* p) { return true; }

extern "C" bool fn_025f7a68(void* p) { return true; }

extern "C" bool fn_025f7a70(void* p) { return false; }

extern "C" bool fn_025f7a78(void* p) { return false; }

extern "C" bool fn_025f7a80(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_025f7a98(const void* object) {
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
    unsigned char unknown_0[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_025f7aa0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025f7ac0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025f7ac8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048be68, data_1048be64, data_100f2c30, Token,
                            data_10485ed8, data_10486e88, data_100f2c20, Token, data_10485ed0,
                            data_10486d38, data_100f2c10);

extern "C" bool fn_025f7ad4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
