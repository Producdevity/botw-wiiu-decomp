#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"
#include "botw/virtual_child_forwarding.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100f6158[];

extern "C" void* fn_0260a584(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_100f6158;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0260a5e8(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0260a63c(void*, void*) { return true; }

extern "C" void fn_0260a7c0(void*) {}

extern "C" unsigned data_104d66e8;

extern "C" float data_104d66ec;

extern "C" float data_104d66f0;

extern "C" unsigned data_104d66f4;

extern "C" const float data_100f6150;

extern "C" const float data_100f6154;

extern "C" void fn_0260a7c8() {
    data_104d66e8 = 0;
    data_104d66ec = data_100f6150;
    data_104d66f0 = data_100f6154;
    data_104d66f4 = 0x8004efu;
}

extern "C" bool fn_0260a808(void*) { return false; }

extern "C" bool fn_0260a810(void*) { return false; }

extern "C" bool fn_0260a818(void* p) { return true; }

extern "C" bool fn_0260a820(void* p) { return false; }

extern "C" bool fn_0260a828(void* p) { return false; }

extern "C" bool fn_0260a830(void*) { return true; }

extern "C" void fn_0260a838(void*) {}

extern "C" int fn_0260a848(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0260a850(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0260a870(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0260a878(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bf54, data_1048bf58, data_100f6120, Token,
                            data_10485ed8, data_10486e88, data_100f6110, Token, data_10485ed0,
                            data_10486d38, data_100f6100);

extern "C" bool fn_0260a884(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" bool fn_0260a940(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_0260a97c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}
