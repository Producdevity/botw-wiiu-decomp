#include "botw/ghs_intrinsics.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0252f898(void* p) { return (char*)p + 68; }

extern "C" void fn_025d9580(void* object, void* other);

extern "C" void fn_025300a4(void* context);

extern "C" void fn_025300d4(void* context, void* other) {
    __schedule_barrier();
    fn_025d9580(context, other);
    fn_025300a4(context);
}

typedef signed char s8;

typedef int s32;

extern "C" void fn_025306a0(void*);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" s32 data_100d7608;

namespace {
struct Object {
    char unknown_0[0xD8];
    s8 flag;
};
} // namespace

extern "C" void fn_0253084c(void* object) {
    fn_025306a0(object);
    ((Object*)object)->flag = 0;
    fn_037b8284(object, &data_100d7608, 0);
}

extern "C" void fn_025daec8(void* context);

extern "C" void fn_02530b1c(void* context) {
    __schedule_barrier();
    fn_025daec8(context);
    fn_025306a0(context);
}

extern "C" bool fn_0253111c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02531128(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02531134(void* p) { return false; }

extern "C" bool fn_0253113c(void* p) { return false; }

extern "C" bool fn_02531144(void* p) { return true; }

extern "C" bool fn_0253114c(void* p) { return false; }

extern "C" bool fn_02531154(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0253116c(const void* object) {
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

extern "C" void* fn_02531174(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02531194(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0253119c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_025311a8(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" unsigned fn_025311e4(void* p) { return *(unsigned*)(*(char**)((char*)p + 40) + 0); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b708, data_1048b704, data_100d7528, Pointer,
                            data_1048b3d8, data_1048b3dc, data_100d7518, Pointer, data_10485ed8,
                            data_10486e88, data_100d7508, Pointer, data_10485ed0, data_10486d38,
                            data_100d74f8);

extern "C" bool fn_02531210(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
