#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned data_104c786c;

extern "C" float data_104c7870;

extern "C" float data_104c7874;

extern "C" unsigned data_104c7878;

extern "C" const float data_100b6994;

extern "C" const float data_100b6998;

extern "C" void fn_02444fb4() {
    data_104c786c = 0;
    data_104c7870 = data_100b6994;
    data_104c7874 = data_100b6998;
    data_104c7878 = 0x8004efu;
}

extern "C" bool fn_02444ff4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02445000(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0244500c(void* p) { return false; }

extern "C" bool fn_02445014(void* p) { return false; }

extern "C" bool fn_0244501c(void* p) { return true; }

extern "C" bool fn_02445024(void* p) { return false; }

extern "C" bool fn_0244502c(void* p) { return false; }

extern "C" bool fn_02445034(void* p) { return true; }

extern "C" void* fn_02445040(void*, void*) { return 0; }

extern "C" int fn_02445048(const void*) { return 0; }

extern "C" bool fn_02445050(void* p) { return true; }

extern "C" void* fn_02445058(const void*) { return 0; }

extern "C" bool fn_02445060(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02445074(void*) {}

extern "C" void* fn_02445078(const void*, unsigned int) { return 0; }

extern "C" bool fn_02445080(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_024450d8, Token, data_1048add4, data_1048add8,
                            data_100b6974, Token, data_104877bc, data_104877c0, data_100b6964,
                            Pointer, data_1048739c, data_104873a0, data_100b6954, Token,
                            data_10487388, data_10487384, data_100b6944, Token, data_10487130,
                            data_10487158, data_100b6934, Pointer, data_10485ed4, data_10486d3c,
                            data_100b6924, Token, data_10485ed0, data_10486d38, data_100b6914);

extern "C" bool fn_024450d8(const void*, const RuntimeTag* other) {
    return RuntimeType_024450d8::isDerivedFrom(other);
}
