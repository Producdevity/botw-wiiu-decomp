#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_03119680(void* object, unsigned flags);

extern "C" void fn_03117f30(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03119680, 0, 0>(object, release_flags);
}

extern "C" unsigned data_1054b19c;

extern "C" float data_1054b1a0;

extern "C" float data_1054b1a4;

extern "C" unsigned data_1054b1a8;

extern "C" const float data_102825c4;

extern "C" const float data_102825c8;

extern "C" void fn_03118ec8() {
    data_1054b19c = 0;
    data_1054b1a0 = data_102825c4;
    data_1054b1a4 = data_102825c8;
    data_1054b1a8 = 0x8004efu;
}

extern "C" bool fn_03118f08(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_03118f4c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_03118f90(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_03118f9c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_03118fa8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_03118fb4(void* p) { return false; }

extern "C" bool fn_03118fbc(void* p) { return false; }

extern "C" bool fn_03118fc4(void* p) { return true; }

extern "C" bool fn_03118fcc(void* p) { return false; }

extern "C" bool fn_03118fd4(void* p) { return false; }

extern "C" bool fn_03118fdc(void* p) { return true; }

extern "C" void* fn_03118fe8(void*, void*) { return 0; }

extern "C" int fn_03118ff0(const void*) { return 0; }

extern "C" bool fn_03118ff8(void* p) { return true; }

extern "C" void* fn_03119000(const void*) { return 0; }

extern "C" bool fn_03119008(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0311901c(void*) {}

extern "C" void* fn_03119020(const void*, unsigned int) { return 0; }

extern "C" bool fn_031194f8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487e80, data_10487e7c, data_1028254c, Pointer,
                            data_10487e78, data_10487e74, data_1028253c, Pointer, data_10485ed4,
                            data_10486d3c, data_1028252c, Pointer, data_10485ed0, data_10486d38,
                            data_1028251c);

extern "C" bool fn_03119500(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
