#include "botw/ghs_intrinsics.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02885858(void* object, unsigned flags) {
    if (object) {
        fn_0378da14(static_cast<unsigned char*>(object) + 0x68);
        fn_037b7d90(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_028858b4(void* p) { return true; }

extern "C" void fn_028858bc(void* context);

extern "C" void fn_02885950(void* context);

extern "C" void fn_028859f8(void* context) {
    __schedule_barrier();
    fn_028858bc(context);
    fn_02885950(context);
}

extern "C" bool fn_0378dacc(void*, void*);

extern "C" void fn_02885f68(void* object, int value) {
    fn_0378dacc((void*)value, *(void**)((char*)object + 48));
}

extern "C" void fn_0249901c(void*, void*);

extern "C" void fn_02885a2c(void*);

extern "C" void* fn_0294f338(void*);

namespace {
struct Object {
    void* owner;
    unsigned char unknown_4[0x64];
    unsigned char handle[4];
};
} // namespace

extern "C" void fn_02886c3c(void** object_slot, void* unused) {
    Object* object = (Object*)object_slot;
    fn_0378da14(object->handle);
    fn_02885a2c(object_slot);
    void* target = fn_0294f338(*object_slot);
    if (target != 0) {
        fn_0249901c(target, (void*)4);
    }
}

extern "C" bool fn_0288719c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_028871e0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_02887224(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02887398(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028873a4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028873b0(void* p) { return false; }

extern "C" bool fn_028873b8(void* p) { return false; }

extern "C" bool fn_028873c0(void* p) { return true; }

extern "C" bool fn_028873c8(void* p) { return false; }

extern "C" bool fn_028873d0(void* p) { return false; }

extern "C" bool fn_028873d8(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0288785c(const void* object) {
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

extern "C" void* fn_02887864(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02887884(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0288788c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d864, data_1048d860, data_1014d7a4, Token,
                            data_10485ed8, data_10486e88, data_1014d794, Token, data_10485ed0,
                            data_10486d38, data_1014d784);

extern "C" bool fn_02887898(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
