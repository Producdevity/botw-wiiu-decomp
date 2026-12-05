#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1002dc1c[];

extern "C" void* fn_0214bae4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1002dc1c;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0214bb48(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0214bb9c(void* p) { return true; }

extern "C" unsigned data_104a2310;

extern "C" float data_104a2314;

extern "C" float data_104a2318;

extern "C" unsigned data_104a231c;

extern "C" const float data_1002dc14;

extern "C" const float data_1002dc18;

extern "C" void fn_0214bc14() {
    data_104a2310 = 0;
    data_104a2314 = data_1002dc14;
    data_104a2318 = data_1002dc18;
    data_104a231c = 0x8004efu;
}

extern "C" bool fn_0214bc54(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0214bc60(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0214bc6c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0214bc78(void* p) { return false; }

extern "C" bool fn_0214bc80(void* p) { return false; }

extern "C" bool fn_0214bc88(void* p) { return true; }

extern "C" bool fn_0214bc90(void* p) { return false; }

extern "C" bool fn_0214bc98(void* p) { return false; }

extern "C" bool fn_0214bca0(void* p) { return true; }

extern "C" void* fn_0214bcac(void*, void*) { return 0; }

extern "C" int fn_0214bcb4(const void*) { return 0; }

extern "C" bool fn_0214bcbc(void* p) { return true; }

extern "C" void* fn_0214bcc4(const void*) { return 0; }

extern "C" bool fn_0214bccc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0214bce0(void*) {}

extern "C" void* fn_0214bce4(const void*, unsigned int) { return 0; }

extern "C" bool fn_0214bcec(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487d50, data_10487d54, data_1002dc04, Token,
                            data_10485ed4, data_10486d3c, data_1002dbf4, Token, data_10485ed0,
                            data_10486d38, data_1002dbe4);

extern "C" bool fn_0214bcf4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
