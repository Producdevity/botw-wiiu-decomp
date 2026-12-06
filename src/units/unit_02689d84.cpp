#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0294f720(void*, int, void*);

namespace {
struct Vtable {
    void* slots[255];
    int (*call)(void*);
};

struct Target {
    unsigned char unknown_0[0xE8];
    Vtable* vtable;
};

struct Holder {
    Target* target;
    unsigned char unknown_4[0x3C];
    unsigned char member[1];
};
} // namespace

extern "C" void fn_02688f6c(void** object) {
    Holder* self = reinterpret_cast<Holder*>(object);
    Target* target = self->target;
    target->vtable->call(target);
    fn_0294f720(self->target, 4, self->member);
}

extern "C" void fn_02688f6c(void** object);

extern "C" void fn_02688fb8(void* context);

extern "C" void fn_02688fc8(void** context) {
    __schedule_barrier();
    fn_02688f6c(context);
    fn_02688fb8(context);
}

extern "C" void fn_0370de48(void*, int);

extern "C" void fn_0370e02c(void*);

namespace {
struct Owner {
    char unknown_0[0x394];
    void* component;
};
} // namespace

extern "C" void fn_02689a94(void** object) {
    Owner* owner;
    void* component;

    owner = static_cast<Owner*>(*object);
    if (owner != 0) {
        component = owner->component;
        if (component != 0) {
            fn_0370e02c(component);
            fn_0370de48(component, 1);
        }
    }
}

extern "C" void fn_02689a84(void* context);

extern "C" void fn_02689a94(void** object);

extern "C" void fn_02689ae4(void** context) {
    __schedule_barrier();
    fn_02689a84(context);
    fn_02689a94(context);
}

extern "C" void fn_02689d6c(void*, void*, void*, void*, void*, int* p) {
    if (*p != -1)
        *p = 1;
}

extern "C" bool fn_02689dd8(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02689de4(void* p) { return false; }

extern "C" bool fn_02689dec(void* p) { return false; }

extern "C" bool fn_02689df4(void* p) { return true; }

extern "C" bool fn_02689dfc(void* p) { return false; }

extern "C" bool fn_02689e04(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02689e1c(const void* object) {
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

extern "C" void* fn_02689e24(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02689e44(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02689e4c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_02689e5c(void* p) { return (char*)p + 16; }

extern "C" void fn_02689e64(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c4a0, data_1048c49c, data_101097a8, Token,
                            data_10485ed8, data_10486e88, data_10109770, Token, data_10485ed0,
                            data_10486d38, data_10109760);

extern "C" bool fn_02689e78(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
