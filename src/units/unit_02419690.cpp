#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100aec04[];

extern "C" void* fn_024195b8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100aec04;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0241961c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02419670(void*, void*) { return true; }

extern "C" void fn_02419688(void*) {}

extern "C" unsigned data_104c5e98;

extern "C" float data_104c5e9c;

extern "C" float data_104c5ea0;

extern "C" unsigned data_104c5ea4;

extern "C" const float data_100aebfc;

extern "C" const float data_100aec00;

extern "C" void fn_02419690() {
    data_104c5e98 = 0;
    data_104c5e9c = data_100aebfc;
    data_104c5ea0 = data_100aec00;
    data_104c5ea4 = 0x8004efu;
}

extern "C" bool fn_024196d0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024196dc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024196e8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_024196f4(void*) { return false; }

extern "C" bool fn_024196fc(void*) { return false; }

extern "C" bool fn_02419704(void* p) { return true; }

extern "C" bool fn_0241970c(void* p) { return false; }

extern "C" bool fn_02419714(void* p) { return false; }

extern "C" bool fn_0241971c(void*) { return true; }

extern "C" void fn_02419724(void*) {}

extern "C" void* fn_02419728(void*, void*) { return 0; }

extern "C" int fn_02419730(const void*) { return 0; }

extern "C" bool fn_02419738(void*, void*, void*) { return true; }

extern "C" void* fn_02419740(const void*) { return 0; }

extern "C" bool fn_02419748(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0241975c(void*) {}

extern "C" void* fn_02419760(const void*, unsigned int) { return 0; }

extern "C" bool fn_02419768(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ab34, data_1048ab38, data_100aebec, Token,
                            data_10485ed4, data_10486d3c, data_100aebdc, Token, data_10485ed0,
                            data_10486d38, data_100aebcc);

extern "C" bool fn_02419770(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
