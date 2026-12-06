#include "botw/descriptor_predicate.h"
#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_025e83d8(void*);

extern "C" void fn_0288ac9c(void*, void*, void*);

extern "C" void fn_0294f828(void*, void*);

namespace {
struct Object {
    void* owner;
    char unknown_4[0x17C];
    char field_180;
};
} // namespace

extern "C" void fn_0288b6bc(void** object) {
    Object* self = (Object*)object;
    fn_0294f828(self->owner, &self->field_180);
    fn_0288ac9c(object, 0, 0);
    fn_025e83d8(object);
}

extern "C" bool fn_0288c394(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0288c3a0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0288c3ac(void* p) { return false; }

extern "C" bool fn_0288c3b4(void* p) { return false; }

extern "C" bool fn_0288c3bc(void* p) { return true; }

extern "C" bool fn_0288c3c4(void* p) { return false; }

extern "C" bool fn_0288c3cc(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0288c3e4(const void* object) {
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

extern "C" void* fn_0288c3ec(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0288c40c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0288c414(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" char data_1014e560[];

extern "C" char data_10263910[];

extern "C" bool fn_0288c424(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_1014e560;
    return fn_037b82e8(receiver, &descriptor);
}

extern "C" char data_1014e428[];

extern "C" bool fn_0288c4d0(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_1014e428;
    return fn_037b82e8(receiver, &descriptor);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d890, data_1048d894, data_1014e4c0, Pointer,
                            data_104892c8, data_1048b1fc, data_1014e458, Pointer, data_10485ed8,
                            data_10486e88, data_1014e448, Pointer, data_10485ed0, data_10486d38,
                            data_1014e438);

extern "C" bool fn_0288c58c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
