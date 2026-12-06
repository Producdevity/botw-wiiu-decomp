#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100e4a34[];

extern "C" void* fn_02581a5c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_100e4a34;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02581ac0(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02581b14(void*, void*) { return true; }

extern "C" void fn_02581f4c(void*) {}

extern "C" bool fn_02581f54(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_0258221c(void*) { return false; }

extern "C" bool fn_02582224(void*) { return false; }

extern "C" bool fn_0258222c(void* p) { return true; }

extern "C" bool fn_02582234(void* p) { return false; }

extern "C" bool fn_0258223c(void* p) { return false; }

extern "C" bool fn_02582244(void*) { return true; }

extern "C" void fn_0258224c(void*) {}

extern "C" int fn_0258225c(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02582264(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02582284(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0258228c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bb10, data_1048bb14, data_100e4948, Token,
                            data_10485ed8, data_10486e88, data_100e4938, Token, data_10485ed0,
                            data_10486d38, data_100e4928);

extern "C" bool fn_02582298(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
