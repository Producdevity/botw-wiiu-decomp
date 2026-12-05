#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10057904[];

extern "C" void* fn_02219470(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10057904;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022194d4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02219528(void*, void*) { return true; }

extern "C" void fn_022195a0(void*) {}

extern "C" unsigned data_104ad380;

extern "C" float data_104ad384;

extern "C" float data_104ad388;

extern "C" unsigned data_104ad38c;

extern "C" const float data_100578fc;

extern "C" const float data_10057900;

extern "C" void fn_022195a8() {
    data_104ad380 = 0;
    data_104ad384 = data_100578fc;
    data_104ad388 = data_10057900;
    data_104ad38c = 0x8004efu;
}

extern "C" bool fn_022195e8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022195f4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02219600(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0221960c(void*) { return false; }

extern "C" bool fn_02219614(void*) { return false; }

extern "C" bool fn_0221961c(void* p) { return true; }

extern "C" bool fn_02219624(void* p) { return false; }

extern "C" bool fn_0221962c(void* p) { return false; }

extern "C" bool fn_02219634(void*) { return true; }

extern "C" void fn_0221963c(void*) {}

extern "C" void* fn_02219640(void*, void*) { return 0; }

extern "C" int fn_02219648(const void*) { return 0; }

extern "C" bool fn_02219650(void*, void*, void*) { return true; }

extern "C" void* fn_02219658(const void*) { return 0; }

extern "C" bool fn_02219660(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02219674(void*) {}

extern "C" void* fn_02219678(const void*, unsigned int) { return 0; }

extern "C" bool fn_02219680(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488ce8, data_10488cec, data_100578ec, Token,
                            data_10485ed4, data_10486d3c, data_100578dc, Token, data_10485ed0,
                            data_10486d38, data_100578cc);

extern "C" bool fn_02219688(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
