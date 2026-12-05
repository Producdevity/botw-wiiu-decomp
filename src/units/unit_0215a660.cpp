#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10030b4c[];

extern "C" void* fn_0215a1d8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10030b4c;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0215a244(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0215a298(void*, void*) { return true; }

extern "C" void fn_0215a4f4(void*) {}

extern "C" unsigned data_104a2f98;

extern "C" float data_104a2f9c;

extern "C" float data_104a2fa0;

extern "C" unsigned data_104a2fa4;

extern "C" const float data_10030b44;

extern "C" const float data_10030b48;

extern "C" void fn_0215a660() {
    data_104a2f98 = 0;
    data_104a2f9c = data_10030b44;
    data_104a2fa0 = data_10030b48;
    data_104a2fa4 = 0x8004efu;
}

extern "C" bool fn_0215a6a0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_0215a6e4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0215a6f0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0215a6fc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0215a708(void*) { return false; }

extern "C" bool fn_0215a710(void*) { return false; }

extern "C" bool fn_0215a718(void* p) { return true; }

extern "C" bool fn_0215a720(void* p) { return false; }

extern "C" bool fn_0215a728(void* p) { return false; }

extern "C" bool fn_0215a730(void*) { return true; }

extern "C" void fn_0215a738(void*) {}

extern "C" void* fn_0215a73c(void*, void*) { return 0; }

extern "C" int fn_0215a744(const void*) { return 0; }

extern "C" bool fn_0215a74c(void*, void*, void*) { return true; }

extern "C" void* fn_0215a754(const void*) { return 0; }

extern "C" bool fn_0215a75c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0215a770(void*) {}

extern "C" void* fn_0215a774(const void*, unsigned int) { return 0; }

extern "C" bool fn_0215a90c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487e68, data_10487e6c, data_10030adc, Token,
                            data_10485ed4, data_10486d3c, data_10030acc, Token, data_10485ed0,
                            data_10486d38, data_10030abc);

extern "C" bool fn_0215a914(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
