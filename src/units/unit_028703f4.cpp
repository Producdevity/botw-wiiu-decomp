#include "botw/ghs_intrinsics.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

struct DualInterfaceObject;

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_039883bc(DualInterfaceObject* object, unsigned flags);

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0286e2c4(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_039883bc((DualInterfaceObject*)((char*)object + 76), 2U);
        fn_039883bc((DualInterfaceObject*)((char*)object + 44), 2U);
        fn_037b7d90(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

// TYPE-UNRESOLVED flags

namespace {
struct Object {
    char unknown_0[0x20];
    int state;
    char unknown_24[4];
    char flag;
};
} // namespace

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" int data_1014a264;

extern "C" void fn_0286fc2c(void* self) {
    Object* object = (Object*)self;
    fn_037b8284(self, &data_1014a264, 0);
    object->state = 1;
    object->flag = 0;
}

extern "C" int data_1014a290;

extern "C" void fn_0286fd84(void* self) {
    Object* object = (Object*)self;
    fn_037b8284(self, &data_1014a290, 0);
    object->state = 1;
    object->flag = 0;
}

extern "C" bool fn_02870468(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_028705dc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028705e8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028705f4(void* p) { return false; }

extern "C" bool fn_028705fc(void* p) { return false; }

extern "C" bool fn_02870604(void* p) { return true; }

extern "C" bool fn_0287060c(void* p) { return false; }

extern "C" bool fn_02870614(void* p) { return false; }

extern "C" bool fn_0287061c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02870780(const void* object) {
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

extern "C" void* fn_02870788(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028707a8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028707b0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d7a4, data_1048d7a0, data_1014a198, Token,
                            data_10485ed8, data_10486e88, data_1014a188, Token, data_10485ed0,
                            data_10486d38, data_1014a178);

extern "C" bool fn_02870834(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
