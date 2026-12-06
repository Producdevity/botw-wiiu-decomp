#include "botw/pointer_array_accessors.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/ghs_intrinsics.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_028539a0(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_028539dc(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_037b7d90(void*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0378da14((char*)object + 0x30);
        fn_037b7d90(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_02853aec(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_02853b48(void* p) { return true; }

extern "C" bool fn_02854904(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02854a78(void* p) { return false; }

extern "C" bool fn_02854a80(void* p) { return false; }

extern "C" bool fn_02854a88(void* p) { return true; }

extern "C" bool fn_02854a90(void* p) { return false; }

extern "C" bool fn_02854a98(void* p) { return false; }

extern "C" bool fn_02854aa0(void* p) { return true; }

extern "C" int fn_02854db4(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02854dbc(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02854ddc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02854de4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d6c4, data_1048d6c0, data_10146ad8, Token,
                            data_10485ed8, data_10486e88, data_10146ac8, Token, data_10485ed0,
                            data_10486d38, data_10146ab8);

extern "C" bool fn_02854df0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
