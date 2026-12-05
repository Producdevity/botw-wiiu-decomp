#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10012360[];

extern "C" void* fn_020925f8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10012360;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0209265c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_020926b0(void*, void*) { return true; }

extern "C" void fn_020926cc(void*) {}

extern "C" unsigned data_1049cbb4;

extern "C" float data_1049cbb8;

extern "C" float data_1049cbbc;

extern "C" unsigned data_1049cbc0;

extern "C" const float data_10012358;

extern "C" const float data_1001235c;

extern "C" void fn_020926d4() {
    data_1049cbb4 = 0;
    data_1049cbb8 = data_10012358;
    data_1049cbbc = data_1001235c;
    data_1049cbc0 = 0x8004efu;
}

extern "C" bool fn_02092714(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02092720(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0209272c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02092738(void*) { return false; }

extern "C" bool fn_02092740(void*) { return false; }

extern "C" bool fn_02092748(void* p) { return true; }

extern "C" bool fn_02092750(void* p) { return false; }

extern "C" bool fn_02092758(void* p) { return false; }

extern "C" bool fn_02092760(void*) { return true; }

extern "C" void fn_02092768(void*) {}

extern "C" void* fn_0209276c(void*, void*) { return 0; }

extern "C" int fn_02092774(const void*) { return 0; }

extern "C" bool fn_0209277c(void*, void*, void*) { return true; }

extern "C" void* fn_02092784(const void*) { return 0; }

extern "C" bool fn_0209278c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020927a0(void*) {}

extern "C" void* fn_020927a4(const void*, unsigned int) { return 0; }

extern "C" bool fn_020927ac(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104871a4, data_104871a8, data_10012348, Token,
                            data_10485ed4, data_10486d3c, data_10012338, Token, data_10485ed0,
                            data_10486d38, data_10012328);

extern "C" bool fn_020927b4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
