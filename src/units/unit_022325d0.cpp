#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_022327f8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02232804(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02232810(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0223281c(void* p) { return false; }

extern "C" bool fn_02232824(void* p) { return false; }

extern "C" bool fn_0223282c(void* p) { return true; }

extern "C" bool fn_02232834(void* p) { return false; }

extern "C" bool fn_0223283c(void* p) { return false; }

extern "C" bool fn_02232844(void* p) { return true; }

extern "C" void* fn_02232850(void*, void*) { return 0; }

extern "C" int fn_02232858(const void*) { return 0; }

extern "C" bool fn_02232860(void* p) { return true; }

extern "C" void* fn_02232868(const void*) { return 0; }

extern "C" bool fn_02232870(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02232884(void*) {}

extern "C" void* fn_02232888(const void*, unsigned int) { return 0; }

extern "C" bool fn_02232890(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3_IS(Chain, Pointer, data_10487b54, data_10488774, data_1005d1cc, Pointer,
                               data_10487b50, data_10488778, data_1005d19c, Pointer, data_10485ecc,
                               data_10487120, data_1005d0ec);

extern "C" bool fn_02232910(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
