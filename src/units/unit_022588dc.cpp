#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void fn_022579d0(void* object, unsigned flags);

extern "C" void fn_022586d0(void* object, unsigned flags) {
    teardown::destroy<fn_022579d0, 0, 0>(object, flags);
}

extern "C" void fn_02257ae4(void*);

extern "C" void fn_0379241c(void*, float);

extern "C" float data_100637d0;

extern "C" float data_100637e0;

namespace {
struct FloatValueOwner {
    char unknown_0[0x3C];
    float value;
};
} // namespace

extern "C" void fn_02258784(void* object) {
    if (static_cast<FloatValueOwner*>(object)->value > data_100637d0) {
        fn_0379241c(&static_cast<FloatValueOwner*>(object)->value, data_100637e0);
    }
    fn_02257ae4(object);
}

extern "C" bool fn_02258b04(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02258b10(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02258b1c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02258b28(void*) { return false; }

extern "C" bool fn_02258b30(void*) { return false; }

extern "C" bool fn_02258b38(void* p) { return true; }

extern "C" bool fn_02258b40(void* p) { return false; }

extern "C" bool fn_02258b48(void* p) { return false; }

extern "C" bool fn_02258b50(void*) { return true; }

extern "C" void fn_02258b58(void*) {}

extern "C" void* fn_02258b5c(void*, void*) { return 0; }

extern "C" int fn_02258b64(const void*) { return 0; }

extern "C" bool fn_02258b6c(void*, void*, void*) { return true; }

extern "C" void* fn_02258b74(const void*) { return 0; }

extern "C" bool fn_02258b7c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02258b90(void*) {}

extern "C" void* fn_02258b94(const void*, unsigned int) { return 0; }

extern "C" bool fn_02258b9c(void*, const void*) { return true; }
