#include "botw/lookup_copy.h"
#include "botw/pointer_array_accessors.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02508228(void* p) { return true; }

typedef int s32;

extern "C" void fn_025964c4(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_100d293c;

namespace {
struct SubobjectOwner {
    char unknown_0[0x4C];
    char member;
};
} // namespace

extern "C" void fn_02508c4c(void* object) {
    struct {
        const void* first;
        const void* second;
    } registration;

    fn_025964c4(object);
    registration.second = &data_10263910;
    registration.first = &data_100d293c;
    fn_030e9be0(object, &static_cast<SubobjectOwner*>(object)->member, &registration.first);
}

extern "C" bool fn_02508ec8(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0250903c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02509048(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02509054(void* p) { return false; }

extern "C" bool fn_0250905c(void* p) { return false; }

extern "C" bool fn_02509064(void* p) { return true; }

extern "C" bool fn_0250906c(void* p) { return false; }

extern "C" bool fn_02509074(void* p) { return false; }

extern "C" bool fn_0250907c(void* p) { return true; }

extern "C" int fn_025091e0(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_025091e8(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02509208(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02509210(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0250921c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_02509258(void* p) { return true; }

typedef bool (*Query)(void*);

extern "C" bool fn_02509260(void* p) {
    void* const* vtable = *(void* const* const*)((char*)p + 12);
    return !((Query)vtable[83])(p);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b56c, data_1048b568, data_100d28ac, Pointer,
                            data_1048b288, data_1048b284, data_100d2864, Pointer, data_10485ed8,
                            data_10486e88, data_100d2854, Pointer, data_10485ed0, data_10486d38,
                            data_100d2844);

extern "C" bool fn_02509298(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
