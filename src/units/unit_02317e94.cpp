#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10083e50[];

extern "C" void* fn_02317d8c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10083e50;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02317df0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" void* fn_03076b58(void* self);

extern "C" void fn_03076630();

extern "C" bool fn_02317e44(void* self) {
    if (!fn_03076b58(self)) {
        fn_03076630();
        return true;
    }
    return false;
}

extern "C" bool fn_02317e88(void*, void*) { return true; }

extern "C" bool fn_023180a8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023180b4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023180c0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023180cc(void*) { return false; }

extern "C" bool fn_023180d4(void*) { return false; }

extern "C" void fn_023180e0(void*) {}

extern "C" bool fn_023180e4(void* p) { return false; }

extern "C" bool fn_023180ec(void* p) { return false; }

extern "C" bool fn_023180f4(void*) { return true; }

extern "C" void fn_023180fc(void*) {}

extern "C" void* fn_02318100(void*, void*) { return 0; }

extern "C" int fn_02318108(const void*) { return 0; }

extern "C" bool fn_02318110(void*, void*, void*) { return true; }

extern "C" void* fn_02318118(const void*) { return 0; }

extern "C" bool fn_02318120(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02318134(void*) {}

extern "C" void* fn_02318138(const void*, unsigned int) { return 0; }

extern "C" bool fn_02318144(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489d38, data_10489d3c, data_10083e2c, Token,
                            data_10485ed4, data_10486d3c, data_10083e1c, Token, data_10485ed0,
                            data_10486d38, data_10083e0c);

extern "C" bool fn_0231814c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
