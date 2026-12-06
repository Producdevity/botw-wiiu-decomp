#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02d00e0c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_02d00e60(const unsigned char*) { return false; }

extern "C" bool fn_02d00e68(void*, void*) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_101de864[];

extern "C" void* fn_02d00e70(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_101de864;
    return storage;
}

extern "C" bool fn_02d00fa0(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_02d01360(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02d0136c(void*) { return false; }

extern "C" bool fn_02d01374(void*) { return false; }

extern "C" bool fn_02d0137c(void* p) { return true; }

extern "C" bool fn_02d01388(void* p) { return false; }

extern "C" bool fn_02d01390(void* p) { return false; }

extern "C" bool fn_02d01398(void*) { return true; }

extern "C" void fn_02d013a0(void*) {}

extern "C" int fn_02d013b0(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02d013b8(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02d013d8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02d013e0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104901ec, data_10491194, data_101de824, Token,
                            data_10485ed8, data_10486e88, data_101de814, Token, data_10485ed0,
                            data_10486d38, data_101de804);

extern "C" bool fn_02d013ec(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
