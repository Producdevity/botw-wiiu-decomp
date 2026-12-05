#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10032c1c[];

extern "C" void* fn_02163404(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10032c1c;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02163468(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" void fn_0307757c(void* context);

extern "C" int fn_021634bc(void* context) {
    fn_0307757c(context);
    return true;
}

extern "C" bool fn_021634e0(void*, void*) { return true; }

extern "C" bool fn_02163700(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0216370c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02163718(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02163724(void*) { return false; }

extern "C" bool fn_0216372c(void*) { return false; }

extern "C" void fn_02163738(void*) {}

extern "C" bool fn_0216373c(void* p) { return false; }

extern "C" bool fn_02163744(void* p) { return false; }

extern "C" bool fn_0216374c(void*) { return true; }

extern "C" void fn_02163754(void*) {}

extern "C" void* fn_02163758(void*, void*) { return 0; }

extern "C" int fn_02163760(const void*) { return 0; }

extern "C" bool fn_02163768(void*, void*, void*) { return true; }

extern "C" void* fn_02163770(const void*) { return 0; }

extern "C" bool fn_02163778(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0216378c(void*) {}

extern "C" void* fn_02163790(const void*, unsigned int) { return 0; }

extern "C" bool fn_0216379c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487f20, data_10487f24, data_10032bf8, Token,
                            data_10485ed4, data_10486d3c, data_10032be8, Token, data_10485ed0,
                            data_10486d38, data_10032bd8);

extern "C" bool fn_021637a4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
