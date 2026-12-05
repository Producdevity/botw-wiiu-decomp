#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023b520c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_023b538c(void* p) { return true; }

extern "C" unsigned data_104c091c;

extern "C" float data_104c0920;

extern "C" float data_104c0924;

extern "C" unsigned data_104c0928;

extern "C" const float data_1009e770;

extern "C" const float data_1009e774;

extern "C" void fn_023b59d4() {
    data_104c091c = 0;
    data_104c0920 = data_1009e770;
    data_104c0924 = data_1009e774;
    data_104c0928 = 0x8004efu;
}

extern "C" bool fn_023b5a14(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023b5a20(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023b5a2c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023b5a38(void* p) { return false; }

extern "C" bool fn_023b5a40(void* p) { return false; }

extern "C" bool fn_023b5a48(void* p) { return true; }

extern "C" bool fn_023b5a50(void* p) { return false; }

extern "C" bool fn_023b5a58(void* p) { return false; }

extern "C" bool fn_023b5a60(void* p) { return true; }

extern "C" void* fn_023b5a6c(void*, void*) { return 0; }

extern "C" int fn_023b5a74(const void*) { return 0; }

extern "C" bool fn_023b5a7c(void* p) { return true; }

extern "C" void* fn_023b5a84(const void*) { return 0; }

extern "C" bool fn_023b5a8c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023b5aa0(void*) {}

extern "C" void* fn_023b5aa4(const void*, unsigned int) { return 0; }

extern "C" bool fn_023b5aac(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a61c, data_1048a620, data_1009e71c, Pointer,
                            data_10487130, data_10487158, data_1009e70c, Pointer, data_10485ed4,
                            data_10486d3c, data_1009e6fc, Pointer, data_10485ed0, data_10486d38,
                            data_1009e6ec);

extern "C" bool fn_023b5ab4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
