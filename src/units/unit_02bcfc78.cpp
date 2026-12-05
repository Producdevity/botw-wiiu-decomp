#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned data_1050e960;

extern "C" float data_1050e964;

extern "C" float data_1050e968;

extern "C" unsigned data_1050e96c;

extern "C" const float data_101b9bd8;

extern "C" const float data_101b9bdc;

extern "C" void fn_02bcfc78() {
    data_1050e960 = 0;
    data_1050e964 = data_101b9bd8;
    data_1050e968 = data_101b9bdc;
    data_1050e96c = 0x8004efu;
}

extern "C" bool fn_02bcfd38(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02bcfd44(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02bcfd50(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02bcfd5c(void* p) { return false; }

extern "C" bool fn_02bcfd64(void* p) { return false; }

extern "C" bool fn_02bcfd6c(void* p) { return true; }

extern "C" bool fn_02bcfd74(void* p) { return false; }

extern "C" bool fn_02bcfd7c(void* p) { return false; }

extern "C" bool fn_02bcfd84(void* p) { return true; }

extern "C" void* fn_02bcfd90(void*, void*) { return 0; }

extern "C" int fn_02bcfd98(const void*) { return 0; }

extern "C" bool fn_02bcfda0(void* p) { return true; }

extern "C" void* fn_02bcfda8(const void*) { return 0; }

extern "C" bool fn_02bcfdb0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02bcfdc4(void*) {}

extern "C" void* fn_02bcfdc8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02bcfdd0(void*, const void*) { return true; }

extern "C" bool fn_02bcfdd8(void* p) { return true; }

extern "C" bool fn_02bcfde4(void* p) { return false; }

extern "C" bool fn_02bcfdec(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048fc80, data_104905e4, data_101b9b10, Pointer,
                            data_1048fbdc, data_10490534, data_101b9b00, Pointer, data_10485ed4,
                            data_10486d3c, data_101b9af0, Pointer, data_10485ed0, data_10486d38,
                            data_101b9ae0);

extern "C" bool fn_02bcfdf4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
