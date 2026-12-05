#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10012228[];

extern "C" void* fn_02092380(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10012228;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020923e4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02092438(void*, void*) { return true; }

extern "C" void fn_02092454(void*) {}

extern "C" unsigned data_1049cba4;

extern "C" float data_1049cba8;

extern "C" float data_1049cbac;

extern "C" unsigned data_1049cbb0;

extern "C" const float data_10012220;

extern "C" const float data_10012224;

extern "C" void fn_0209245c() {
    data_1049cba4 = 0;
    data_1049cba8 = data_10012220;
    data_1049cbac = data_10012224;
    data_1049cbb0 = 0x8004efu;
}

extern "C" bool fn_0209249c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020924a8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020924b4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020924c0(void*) { return false; }

extern "C" bool fn_020924c8(void*) { return false; }

extern "C" bool fn_020924d0(void* p) { return true; }

extern "C" bool fn_020924d8(void* p) { return false; }

extern "C" bool fn_020924e0(void* p) { return false; }

extern "C" bool fn_020924e8(void*) { return true; }

extern "C" void fn_020924f0(void*) {}

extern "C" void* fn_020924f4(void*, void*) { return 0; }

extern "C" int fn_020924fc(const void*) { return 0; }

extern "C" bool fn_02092504(void*, void*, void*) { return true; }

extern "C" void* fn_0209250c(const void*) { return 0; }

extern "C" bool fn_02092514(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02092528(void*) {}

extern "C" void* fn_0209252c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02092534(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048719c, data_104871a0, data_10012210, Token,
                            data_10485ed4, data_10486d3c, data_10012200, Token, data_10485ed0,
                            data_10486d38, data_100121f0);

extern "C" bool fn_0209253c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
