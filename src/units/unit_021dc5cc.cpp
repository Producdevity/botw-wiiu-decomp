#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_021dbeb4(void* object, unsigned flags);

extern "C" void fn_021dc32c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_021dbeb4, 0, 0>(object, release_flags);
}

extern "C" unsigned data_104aa3a4;

extern "C" float data_104aa3a8;

extern "C" float data_104aa3ac;

extern "C" unsigned data_104aa3b0;

extern "C" const float data_10049188;

extern "C" const float data_1004918c;

extern "C" void fn_021dc5cc() {
    data_104aa3a4 = 0;
    data_104aa3a8 = data_10049188;
    data_104aa3ac = data_1004918c;
    data_104aa3b0 = 0x8004efu;
}

extern "C" bool fn_021dc60c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021dc618(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021dc624(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021dc630(void* p) { return false; }

extern "C" bool fn_021dc638(void* p) { return false; }

extern "C" bool fn_021dc640(void* p) { return true; }

extern "C" bool fn_021dc648(void* p) { return false; }

extern "C" bool fn_021dc650(void* p) { return false; }

extern "C" bool fn_021dc658(void* p) { return true; }

extern "C" void* fn_021dc664(void*, void*) { return 0; }

extern "C" int fn_021dc66c(const void*) { return 0; }

extern "C" bool fn_021dc674(void* p) { return true; }

extern "C" void* fn_021dc67c(const void*) { return 0; }

extern "C" bool fn_021dc684(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021dc698(void*) {}

extern "C" void* fn_021dc69c(const void*, unsigned int) { return 0; }

extern "C" bool fn_021dc6a4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048870c, data_10488710, data_1004910c, Pointer,
                            data_104886fc, data_10488700, data_100490fc, Pointer, data_10485ed4,
                            data_10486d3c, data_100490ec, Pointer, data_10485ed0, data_10486d38,
                            data_100490dc);

extern "C" bool fn_021dc6ac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
