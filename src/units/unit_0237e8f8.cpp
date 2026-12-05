#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0237aebc(void* object, unsigned flags);

extern "C" void fn_0237ddd8(void* object, unsigned flags) {
    teardown::destroy<fn_0237aebc, 0, 0>(object, flags);
}

extern "C" bool fn_0237eb40(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0237eb4c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0237eb58(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0237eb64(void* p) { return false; }

extern "C" bool fn_0237eb6c(void* p) { return false; }

extern "C" bool fn_0237eb74(void* p) { return true; }

extern "C" bool fn_0237eb7c(void* p) { return false; }

extern "C" bool fn_0237eb84(void* p) { return false; }

extern "C" bool fn_0237eb8c(void* p) { return true; }

extern "C" void* fn_0237eb98(void*, void*) { return 0; }

extern "C" int fn_0237eba0(const void*) { return 0; }

extern "C" bool fn_0237eba8(void* p) { return true; }

extern "C" void* fn_0237ebb0(const void*) { return 0; }

extern "C" bool fn_0237ebb8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0237ebcc(void*) {}

extern "C" void* fn_0237ebd0(const void*, unsigned int) { return 0; }

extern "C" bool fn_0237ebd8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a27c, data_1048a278, data_10093ce0, Pointer,
                            data_1048a274, data_1048a270, data_10093cd0, Pointer, data_10485ed4,
                            data_10486d3c, data_10093cc0, Pointer, data_10485ed0, data_10486d38,
                            data_10093cb0);

extern "C" bool fn_0237ebe0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
