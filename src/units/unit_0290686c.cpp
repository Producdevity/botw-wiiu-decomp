#include "botw/pointer_array_accessors.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_029066a8(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_029066e4(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_101609b0[];

extern "C" void* fn_02906784(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_101609b0;
    return storage;
}

extern "C" bool fn_029067e8(void*, void*) { return true; }

extern "C" void fn_02906864(void*) {}

extern "C" unsigned data_104f0378;

extern "C" float data_104f037c;

extern "C" float data_104f0380;

extern "C" unsigned data_104f0384;

extern "C" const float data_101609a8;

extern "C" const float data_101609ac;

extern "C" void fn_0290686c() {
    data_104f0378 = 0;
    data_104f037c = data_101609a8;
    data_104f0380 = data_101609ac;
    data_104f0384 = 0x8004efu;
}

extern "C" bool fn_029068ac(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_029068b8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_029068c4(void*) { return false; }

extern "C" bool fn_029068cc(void*) { return false; }

extern "C" bool fn_029068d4(void* p) { return true; }

extern "C" bool fn_029068dc(void* p) { return false; }

extern "C" bool fn_029068e4(void* p) { return false; }

extern "C" bool fn_029068ec(void*) { return true; }

extern "C" void fn_029068f4(void*) {}

extern "C" int fn_02906904(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0290690c(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0290692c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02906934(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048dd04, data_1048dd08, data_10160990, Token,
                            data_10485ed8, data_10486e88, data_10160980, Token, data_10485ed0,
                            data_10486d38, data_10160970);

extern "C" bool fn_02906940(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
