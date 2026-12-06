#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02857718(void*, const void*);

extern "C" unsigned char data_101470b8[];

extern "C" void* fn_028573d8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(104);
        if (!storage)
            return storage;
    }
    fn_02857718(storage, arg);
    *(const void**)((char*)storage + 12) = data_101470b8;
    return storage;
}

extern "C" void fn_02857880(void* object, unsigned flags);

extern "C" void fn_0285743c(void* object, unsigned flags) {
    teardown::destroy<fn_02857880, 0, 0>(object, flags);
}

extern "C" unsigned data_104e98c0;

extern "C" float data_104e98c4;

extern "C" float data_104e98c8;

extern "C" unsigned data_104e98cc;

extern "C" const float data_101470b0;

extern "C" const float data_101470b4;

extern "C" void fn_028574a4() {
    data_104e98c0 = 0;
    data_104e98c4 = data_101470b0;
    data_104e98c8 = data_101470b4;
    data_104e98cc = 0x8004efu;
}

extern "C" bool fn_028574e4(void*) { return false; }

extern "C" bool fn_028574ec(void*) { return false; }

extern "C" bool fn_028574f4(void* p) { return true; }

extern "C" bool fn_028574fc(void* p) { return false; }

extern "C" bool fn_02857504(void* p) { return false; }

extern "C" bool fn_0285750c(void*) { return true; }

extern "C" void fn_02857514(void*) {}

extern "C" int fn_02857524(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0285752c(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0285754c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02857554(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_028575d8(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" float fn_02857614(void* p) { return *(float*)((char*)p + 64); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d6e8, data_1048d6ec, data_101470a0, Pointer,
                            data_1048d6d0, data_1048d6d4, data_10147090, Pointer, data_10485ed8,
                            data_10486e88, data_10147080, Pointer, data_10485ed0, data_10486d38,
                            data_10147070);

extern "C" bool fn_0285761c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
