#include "botw/virtual_callback_forwarding.h"

extern "C" bool fn_02ba7bd0(void* p) { return true; }

extern "C" float data_101b4bec;

extern "C" void fn_02ba7c54(void* object) { *(float*)((char*)object + 248) = data_101b4bec; }

extern "C" float fn_02ba7c74(void* p) { return *(float*)((char*)p + 248); }

extern "C" unsigned data_1050e260;

extern "C" float data_1050e264;

extern "C" float data_1050e268;

extern "C" unsigned data_1050e26c;

extern "C" const float data_101b4bf4;

extern "C" const float data_101b4bf8;

extern "C" void fn_02ba7c7c() {
    data_1050e260 = 0;
    data_1050e264 = data_101b4bf4;
    data_1050e268 = data_101b4bf8;
    data_1050e26c = 0x8004efu;
}

extern "C" bool fn_02ba7d68(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02ba7d74(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02ba7d80(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02ba7d8c(void* p) { return false; }

extern "C" bool fn_02ba7d94(void* p) { return false; }

extern "C" bool fn_02ba7d9c(void* p) { return true; }

extern "C" bool fn_02ba7da4(void* p) { return false; }

extern "C" bool fn_02ba7dac(void* p) { return true; }

extern "C" void* fn_02ba7db8(void*, void*) { return 0; }

extern "C" int fn_02ba7dc0(const void*) { return 0; }

extern "C" bool fn_02ba7dc8(void* p) { return true; }

extern "C" void* fn_02ba7dd0(const void*) { return 0; }

extern "C" bool fn_02ba7dd8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02ba7dec(void*) {}

extern "C" void* fn_02ba7df0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02ba7df8(void*, const void*) { return true; }

extern "C" bool fn_02ba7e00(void* p) { return true; }

extern "C" bool fn_02ba7e08(void* p) { return true; }

extern "C" bool fn_02ba7e10(void* p) { return false; }

extern "C" bool fn_02ba7e18(void* p) { return false; }

extern "C" int fn_02ba7e20(void* p) { return -1; }

extern "C" unsigned char data_10549fec[];

extern "C" void* fn_02ba7e2c() { return data_10549fec; }

extern "C" void* fn_02ba7e38() { return data_10549fec; }

extern "C" int fn_02ba7e44(void* p) { return 3; }

extern "C" int fn_02ba7e50(void* p) { return 3; }
