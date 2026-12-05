#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" const float data_101b7f08;

extern "C" float fn_02bc2540(void* p) { return data_101b7f08; }

extern "C" const float data_101b7f0c;

extern "C" float fn_02bc254c(void* p) { return data_101b7f0c; }

extern "C" bool fn_02bc255c(void* p) { return false; }

extern "C" const float data_101b7f10;

extern "C" float fn_02bc2564(void* p) { return data_101b7f10; }

extern "C" void fn_02bc2ec8(void* context);

extern "C" void fn_02bc2f20(void* context);

extern "C" void fn_02bc2f58(void* context) {
    __schedule_barrier();
    fn_02bc2ec8(context);
    fn_02bc2f20(context);
}

extern "C" bool fn_02bc3578(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02bc3584(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02bc3590(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02bc359c(void* p) { return false; }

extern "C" bool fn_02bc35a4(void* p) { return false; }

extern "C" bool fn_02bc35ac(void* p) { return true; }

extern "C" bool fn_02bc35b4(void* p) { return false; }

extern "C" bool fn_02bc35bc(void* p) { return false; }

extern "C" bool fn_02bc35c4(void* p) { return true; }

extern "C" void* fn_02bc35d0(void*, void*) { return 0; }

extern "C" int fn_02bc35d8(const void*) { return 0; }

extern "C" bool fn_02bc35e0(void* p) { return true; }

extern "C" void* fn_02bc35e8(const void*) { return 0; }

extern "C" bool fn_02bc35f0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02bc3604(void*) {}

extern "C" void* fn_02bc3608(const void*, unsigned int) { return 0; }

extern "C" bool fn_02bc3610(void*, const void*) { return true; }

extern "C" bool fn_02bc3618(void* p) { return true; }

extern "C" bool fn_02bc3620(void* p) { return true; }

extern "C" bool fn_02bc3630(void* p) { return true; }

extern "C" const float data_101b81ac;

extern "C" float fn_02bc363c(void* p) { return data_101b81ac; }

extern "C" float fn_02bc3648(void* p) { return data_101b81ac; }

extern "C" const float data_101b81b0;

extern "C" float fn_02bc3654(void* p) { return data_101b81b0; }

extern "C" const float data_101b81b4;

extern "C" float fn_02bc3660(void* p) { return data_101b81b4; }

extern "C" bool fn_02bc3670(void* p) { return false; }

extern "C" const float data_101b81b8;

extern "C" float fn_02bc3678(void* p) { return data_101b81b8; }
