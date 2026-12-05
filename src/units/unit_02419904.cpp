#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100aed3c[];

extern "C" void* fn_0241982c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100aed3c;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02419890(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_024198e4(void*, void*) { return true; }

extern "C" void fn_024198fc(void*) {}

extern "C" unsigned data_104c5ea8;

extern "C" float data_104c5eac;

extern "C" float data_104c5eb0;

extern "C" unsigned data_104c5eb4;

extern "C" const float data_100aed34;

extern "C" const float data_100aed38;

extern "C" void fn_02419904() {
    data_104c5ea8 = 0;
    data_104c5eac = data_100aed34;
    data_104c5eb0 = data_100aed38;
    data_104c5eb4 = 0x8004efu;
}

extern "C" bool fn_02419944(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02419950(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0241995c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02419968(void*) { return false; }

extern "C" bool fn_02419970(void*) { return false; }

extern "C" bool fn_02419978(void* p) { return true; }

extern "C" bool fn_02419980(void* p) { return false; }

extern "C" bool fn_02419988(void* p) { return false; }

extern "C" bool fn_02419990(void*) { return true; }

extern "C" void fn_02419998(void*) {}

extern "C" void* fn_0241999c(void*, void*) { return 0; }

extern "C" int fn_024199a4(const void*) { return 0; }

extern "C" bool fn_024199ac(void*, void*, void*) { return true; }

extern "C" void* fn_024199b4(const void*) { return 0; }

extern "C" bool fn_024199bc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_024199d0(void*) {}

extern "C" void* fn_024199d4(const void*, unsigned int) { return 0; }

extern "C" bool fn_024199dc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ab3c, data_1048ab40, data_100aed24, Token,
                            data_10485ed4, data_10486d3c, data_100aed14, Token, data_10485ed0,
                            data_10486d38, data_100aed04);

extern "C" bool fn_024199e4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
