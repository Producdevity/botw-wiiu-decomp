#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0235722c(void*, const void*);

extern "C" unsigned char data_1008d968[];

extern "C" void* fn_02357578(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(52);
        if (!storage)
            return storage;
    }
    fn_0235722c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1008d968;
    return storage;
}

extern "C" void fn_02357290(void* object, unsigned flags);

extern "C" void fn_023575dc(void* object, unsigned flags) {
    teardown::destroy<fn_02357290, 0, 0>(object, flags);
}

extern "C" unsigned data_104bb42c;

extern "C" float data_104bb430;

extern "C" float data_104bb434;

extern "C" unsigned data_104bb438;

extern "C" const float data_1008d960;

extern "C" const float data_1008d964;

extern "C" void fn_023576d4() {
    data_104bb42c = 0;
    data_104bb430 = data_1008d960;
    data_104bb434 = data_1008d964;
    data_104bb438 = 0x8004efu;
}

extern "C" bool fn_02357714(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02357720(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0235772c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02357738(void*) { return false; }

extern "C" bool fn_02357740(void*) { return false; }

extern "C" bool fn_02357748(void* p) { return true; }

extern "C" bool fn_02357750(void* p) { return false; }

extern "C" bool fn_02357758(void* p) { return false; }

extern "C" bool fn_02357760(void*) { return true; }

extern "C" void fn_02357768(void*) {}

extern "C" void* fn_0235776c(void*, void*) { return 0; }

extern "C" int fn_02357774(const void*) { return 0; }

extern "C" bool fn_0235777c(void*, void*, void*) { return true; }

extern "C" void* fn_02357784(const void*) { return 0; }

extern "C" bool fn_0235778c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023577a0(void*) {}

extern "C" void* fn_023577a4(const void*, unsigned int) { return 0; }

extern "C" bool fn_023577ac(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048a074, data_1048a078, data_1008d950, Pointer,
                            data_10487364, data_10487368, data_1008d940, Pointer, data_1048735c,
                            data_10487360, data_1008d930, Token, data_10485ed4, data_10486d3c,
                            data_1008d920, Token, data_10485ed0, data_10486d38, data_1008d910);

extern "C" bool fn_023577b4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
