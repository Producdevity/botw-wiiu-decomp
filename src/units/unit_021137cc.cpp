#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10024bb0[];

extern "C" void* fn_021136f0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10024bb0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02113754(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021137a8(void*, void*) { return true; }

extern "C" void fn_021137c4(void*) {}

extern "C" unsigned data_1049f7f8;

extern "C" float data_1049f7fc;

extern "C" float data_1049f800;

extern "C" unsigned data_1049f804;

extern "C" const float data_10024ba8;

extern "C" const float data_10024bac;

extern "C" void fn_021137cc() {
    data_1049f7f8 = 0;
    data_1049f7fc = data_10024ba8;
    data_1049f800 = data_10024bac;
    data_1049f804 = 0x8004efu;
}

extern "C" bool fn_0211380c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02113818(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02113824(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02113830(void*) { return false; }

extern "C" bool fn_02113838(void*) { return false; }

extern "C" bool fn_02113840(void* p) { return true; }

extern "C" bool fn_02113848(void* p) { return false; }

extern "C" bool fn_02113850(void* p) { return false; }

extern "C" bool fn_02113858(void*) { return true; }

extern "C" void fn_02113860(void*) {}

extern "C" void* fn_02113864(void*, void*) { return 0; }

extern "C" int fn_0211386c(const void*) { return 0; }

extern "C" bool fn_02113874(void*, void*, void*) { return true; }

extern "C" void* fn_0211387c(const void*) { return 0; }

extern "C" bool fn_02113884(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02113898(void*) {}

extern "C" void* fn_0211389c(const void*, unsigned int) { return 0; }

extern "C" bool fn_021138a4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487998, data_1048799c, data_10024b98, Token,
                            data_10485ed4, data_10486d3c, data_10024b88, Token, data_10485ed0,
                            data_10486d38, data_10024b78);

extern "C" bool fn_021138ac(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
