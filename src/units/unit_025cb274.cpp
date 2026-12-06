#include "botw/ghs_intrinsics.h"
#include "botw/descriptor_predicate.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_037b7d90(void*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0378da14((char*)object + 0x7C);
        fn_037b7d90(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_025c19a0(void* object, unsigned flags) { destroy(object, flags); }

struct Opaque_025c4170_vtable {
    unsigned char unknown_00[28];
    void (*release)(void* handle);
};
struct Opaque_025c4170 {
    unsigned char unknown_00[240];
    unsigned char handle[28];
    unsigned char flag;
    unsigned char unknown_10d[3];
    Opaque_025c4170_vtable* vtable;
    unsigned char unknown_114[80];
    unsigned char guard;
};
extern "C" void fn_0378da14(void* handle);

extern "C" void fn_025c239c(void* object, int value);

extern "C" void fn_025c4170(Opaque_025c4170* self) {
    unsigned char cleared = 0;
    self->flag = cleared;
    fn_0378da14(self->handle);
    self->vtable->release(self->handle);
    if (!self->guard)
        fn_025c239c(self, 1);
}

extern "C" void fn_025c562c(int, int, int, int);

extern "C" void fn_025c5708(int value, int index, int count) {
    fn_025c562c(value, index, 2, count);
}

extern "C" void fn_025c57fc(int value, int index, int count) {
    fn_025c562c(value, index, 3, count);
}

struct Object;

typedef void (*Action)(Object*);

struct Table {
    char unknown_0[300];
    Action second;
    char unknown_130[212];
    Action first;
};

struct Object {
    char unknown_0[12];
    Table* table;
};

extern "C" void fn_025c7a6c(Object* p) {
    p->table->first(p);
    p->table->second(p);
}

extern "C" void* const data_100ed668[];

extern "C" void* fn_025c95c8(void* p, int index) { return data_100ed668[index]; }

extern "C" char data_100edc14[];

extern "C" char data_10263910[];

extern "C" bool fn_025c95dc(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_100edc14;
    return fn_037b82e8(receiver, &descriptor);
}

extern "C" void* fn_0294f338(void* owner);

extern "C" void fn_0249901c(void* entry, void* value);

extern "C" void fn_0294e288(void* owner);

extern "C" void fn_025ca3dc(void** object) {
    void* entry = fn_0294f338(*object);
    if (entry != 0) {
        fn_0249901c(entry, (void*)8);
    }
    fn_0294e288(*object);
}

extern "C" bool fn_025cb4bc(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_025cb630(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025cb63c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025cb648(void* p) { return false; }

extern "C" bool fn_025cb650(void* p) { return false; }

extern "C" bool fn_025cb658(void* p) { return true; }

extern "C" bool fn_025cb660(void* p) { return false; }

extern "C" bool fn_025cb668(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_025cb918(const void* object) {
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

extern "C" void* fn_025cb920(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025cb940(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025cb948(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_025cb958(void* p) { return (char*)p + 16; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b490, data_1048b494, data_100ed560, Token,
                            data_10485ed8, data_10486e88, data_100ed550, Token, data_10485ed0,
                            data_10486d38, data_100ed540);

extern "C" bool fn_025cb960(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
