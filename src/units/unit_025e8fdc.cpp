#include "botw/runtime_type_chain.h"
#include "botw/descriptor_predicate.h"
#include "botw/ghs_intrinsics.h"

extern "C" void fn_025e75b4(void* object) { *(unsigned char*)(*(char**)((char*)object + 116)) = 0; }

extern "C" void fn_025e83d8(void* object) {}

extern "C" unsigned char data_100f1638[];

extern "C" void fn_0294e1d0(void*, void*, void*, void*);

extern "C" int fn_02b62ba8(void);

extern "C" void fn_037b8284(void* receiver, const void* key, void* value);

namespace {
struct Target {
    unsigned char unknown_0[868];
    unsigned int flags;
};

struct Holder {
    Target* target;
};
} // namespace

extern "C" void fn_025e8858(void** object) {
    Holder* self = reinterpret_cast<Holder*>(object);
    fn_0294e1d0(self->target, (void*)(fn_02b62ba8()), 0, 0);
    self->target->flags |= 0x02000000;
    fn_037b8284(object, data_100f1638, 0);
}

namespace {
struct Object {
    void* owner;
    char unknown_4[0x68];
    void** chain;
};
} // namespace

extern "C" void fn_02b7b4fc(void*, void*);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" int data_100f1648;

extern "C" void fn_025e88bc(void* object) {
    Object* view = (Object*)object;
    fn_02b7b4fc(view->owner, *view->chain);
    fn_037b8284(object, &data_100f1648, 0);
}

extern "C" void* fn_0294bb94(void* object);

extern "C" void* fn_025e8af0(void* object) { return fn_0294bb94(*(char**)object); }

extern "C" bool fn_025e9310(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025e931c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025e9328(void* p) { return false; }

extern "C" bool fn_025e9330(void* p) { return false; }

extern "C" bool fn_025e9338(void* p) { return true; }

extern "C" bool fn_025e9340(void* p) { return false; }

extern "C" bool fn_025e9348(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_025e9360(const void* object) {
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

extern "C" void* fn_025e9368(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025e9388(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025e9390(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_025e93a0(void* p) { return (char*)p + 16; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104892c8, data_1048b1fc, data_100f1414, Token,
                            data_10485ed8, data_10486e88, data_100f1404, Token, data_10485ed0,
                            data_10486d38, data_100f13f4);

extern "C" bool fn_025e93a8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" char data_100f14cc[];

extern "C" char data_10263910[];

extern "C" bool fn_025e9464(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_100f14cc;
    return fn_037b82e8(receiver, &descriptor);
}

extern "C" char data_100f13e4[];

extern "C" bool fn_025e9510(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_100f13e4;
    return fn_037b82e8(receiver, &descriptor);
}
