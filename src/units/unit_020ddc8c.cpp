#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020dd7e0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned data_1049e57c;

extern "C" float data_1049e580;

extern "C" float data_1049e584;

extern "C" unsigned data_1049e588;

extern "C" const float data_1001bc70;

extern "C" const float data_1001bc74;

extern "C" void fn_020ddc8c() {
    data_1049e57c = 0;
    data_1049e580 = data_1001bc70;
    data_1049e584 = data_1001bc74;
    data_1049e588 = 0x8004efu;
}

extern "C" void* fn_020ddccc(void* p) { return (char*)p + 28; }

extern "C" bool fn_020ddcd4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020ddce0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020ddcec(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020ddcf8(void* p) { return false; }

extern "C" bool fn_020ddd00(void* p) { return false; }

extern "C" bool fn_020ddd08(void* p) { return true; }

extern "C" bool fn_020ddd10(void* p) { return false; }

extern "C" bool fn_020ddd18(void* p) { return true; }

extern "C" void* fn_020ddd24(void*, void*) { return 0; }

extern "C" int fn_020ddd2c(const void*) { return 0; }

extern "C" bool fn_020ddd34(void* p) { return true; }

extern "C" void* fn_020ddd3c(const void*) { return 0; }

extern "C" bool fn_020ddd44(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020ddd58(void*) {}

extern "C" void* fn_020ddd5c(const void*, unsigned int) { return 0; }

extern "C" bool fn_020ddd64(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487634, data_10487638, data_1001bc60, Pointer,
                            data_10486d78, data_10486e2c, data_1001bc50, Pointer, data_10485ed4,
                            data_10486d3c, data_1001bc40, Pointer, data_10485ed0, data_10486d38,
                            data_1001bc30);

extern "C" bool fn_020ddd74(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
