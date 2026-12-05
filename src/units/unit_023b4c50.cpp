#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_023b476c(void* p) { return true; }

extern "C" unsigned data_104c08fc;

extern "C" float data_104c0900;

extern "C" float data_104c0904;

extern "C" unsigned data_104c0908;

extern "C" const float data_1009e48c;

extern "C" const float data_1009e490;

extern "C" void fn_023b4c50() {
    data_104c08fc = 0;
    data_104c0900 = data_1009e48c;
    data_104c0904 = data_1009e490;
    data_104c0908 = 0x8004efu;
}

extern "C" bool fn_023b4c90(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023b4c9c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023b4ca8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023b4cb4(void* p) { return false; }

extern "C" bool fn_023b4cbc(void* p) { return false; }

extern "C" bool fn_023b4cc4(void* p) { return true; }

extern "C" bool fn_023b4ccc(void* p) { return false; }

extern "C" bool fn_023b4cd4(void* p) { return false; }

extern "C" bool fn_023b4cdc(void* p) { return true; }

extern "C" void* fn_023b4ce8(void*, void*) { return 0; }

extern "C" int fn_023b4cf0(const void*) { return 0; }

extern "C" bool fn_023b4cf8(void* p) { return true; }

extern "C" void* fn_023b4d00(const void*) { return 0; }

extern "C" bool fn_023b4d08(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023b4d1c(void*) {}

extern "C" void* fn_023b4d20(const void*, unsigned int) { return 0; }

extern "C" bool fn_023b4d28(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a60c, data_1048a610, data_1009e44c, Pointer,
                            data_10487130, data_10487158, data_1009e43c, Pointer, data_10485ed4,
                            data_10486d3c, data_1009e42c, Pointer, data_10485ed0, data_10486d38,
                            data_1009e41c);

extern "C" bool fn_023b4d30(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
