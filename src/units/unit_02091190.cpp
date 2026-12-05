#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned data_1049ca14;

extern "C" float data_1049ca18;

extern "C" float data_1049ca1c;

extern "C" unsigned data_1049ca20;

extern "C" const float data_10011b10;

extern "C" const float data_10011b14;

extern "C" void fn_02091190() {
    data_1049ca14 = 0;
    data_1049ca18 = data_10011b10;
    data_1049ca1c = data_10011b14;
    data_1049ca20 = 0x8004efu;
}

extern "C" void* fn_020911d0(void* p) { return (char*)p + 28; }

extern "C" bool fn_020911d8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020911e4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020911f0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020911fc(void* p) { return false; }

extern "C" bool fn_02091204(void* p) { return false; }

extern "C" bool fn_0209120c(void* p) { return true; }

extern "C" bool fn_02091214(void* p) { return false; }

extern "C" bool fn_0209121c(void* p) { return true; }

extern "C" void* fn_02091228(void*, void*) { return 0; }

extern "C" int fn_02091230(const void*) { return 0; }

extern "C" bool fn_02091238(void* p) { return true; }

extern "C" void* fn_02091240(const void*) { return 0; }

extern "C" bool fn_02091248(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0209125c(void*) {}

extern "C" void* fn_02091260(const void*, unsigned int) { return 0; }

extern "C" bool fn_02091268(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048717c, data_10487180, data_10011af0, Pointer,
                            data_10486d78, data_10486e2c, data_10011ae0, Pointer, data_10485ed4,
                            data_10486d3c, data_10011ad0, Pointer, data_10485ed0, data_10486d38,
                            data_10011ac0);

extern "C" bool fn_02091270(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
