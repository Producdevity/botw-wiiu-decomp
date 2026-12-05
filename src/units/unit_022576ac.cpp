#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02253254(void*, const void*);

extern "C" unsigned char data_100632e0[];

extern "C" void* fn_02257584(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_02253254(storage, arg);
    *(const void**)((char*)storage + 12) = data_100632e0;
    return storage;
}

extern "C" unsigned data_104b0468;

extern "C" float data_104b046c;

extern "C" float data_104b0470;

extern "C" unsigned data_104b0474;

extern "C" const float data_100632d8;

extern "C" const float data_100632dc;

extern "C" void fn_022576ac() {
    data_104b0468 = 0;
    data_104b046c = data_100632d8;
    data_104b0470 = data_100632dc;
    data_104b0474 = 0x8004efu;
}

extern "C" bool fn_022576ec(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022576f8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02257704(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02257710(void*) { return false; }

extern "C" bool fn_02257718(void*) { return false; }

extern "C" bool fn_02257720(void* p) { return true; }

extern "C" bool fn_02257728(void* p) { return false; }

extern "C" bool fn_02257730(void* p) { return false; }

extern "C" bool fn_02257738(void*) { return true; }

extern "C" void fn_02257740(void*) {}

extern "C" void* fn_02257744(void*, void*) { return 0; }

extern "C" int fn_0225774c(const void*) { return 0; }

extern "C" bool fn_02257754(void*, void*, void*) { return true; }

extern "C" void* fn_0225775c(const void*) { return 0; }

extern "C" bool fn_02257764(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02257778(void*) {}

extern "C" void* fn_0225777c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02257784(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104890b0, data_104890b4, data_100632a8, Pointer,
                            data_10489048, data_1048904c, data_10063298, Pointer, data_10485ed4,
                            data_10486d3c, data_10063288, Pointer, data_10485ed0, data_10486d38,
                            data_10063278);

extern "C" bool fn_0225778c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
