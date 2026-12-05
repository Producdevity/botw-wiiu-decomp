#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_023213a4(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10085d34[];

extern "C" void* fn_023213ac(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10085d34;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02321410(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" unsigned data_104b93c0;

extern "C" float data_104b93c4;

extern "C" float data_104b93c8;

extern "C" unsigned data_104b93cc;

extern "C" const float data_10085d2c;

extern "C" const float data_10085d30;

extern "C" void fn_023216c8() {
    data_104b93c0 = 0;
    data_104b93c4 = data_10085d2c;
    data_104b93c8 = data_10085d30;
    data_104b93cc = 0x8004efu;
}

extern "C" bool fn_02321708(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02321714(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02321720(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0232172c(void*) { return false; }

extern "C" bool fn_02321734(void*) { return false; }

extern "C" bool fn_0232173c(void*, void*) { return true; }

extern "C" void fn_02321748(void*) {}

extern "C" bool fn_02321750(void* p) { return false; }

extern "C" bool fn_02321758(void* p) { return false; }

extern "C" bool fn_02321760(void*) { return true; }

extern "C" void fn_02321768(void*) {}

extern "C" void* fn_0232176c(void*, void*) { return 0; }

extern "C" int fn_02321774(const void*) { return 0; }

extern "C" bool fn_0232177c(void*, void*, void*) { return true; }

extern "C" void* fn_02321784(const void*) { return 0; }

extern "C" bool fn_0232178c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023217a0(void*) {}

extern "C" void* fn_023217a4(const void*, unsigned int) { return 0; }

extern "C" bool fn_023217b0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489e00, data_10489e04, data_10085ce4, Token,
                            data_10485ed4, data_10486d3c, data_10085cd4, Token, data_10485ed0,
                            data_10486d38, data_10085cc4);

extern "C" bool fn_023217b8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
