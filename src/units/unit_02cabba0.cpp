#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02ca9964(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02ca99b8(const unsigned char*) { return true; }

extern "C" bool fn_02cac54c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cac558(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cac564(void* p) { return false; }

extern "C" bool fn_02cac56c(void* p) { return false; }

extern "C" bool fn_02cac574(void* p) { return true; }

extern "C" bool fn_02cac57c(void* p) { return true; }

extern "C" bool fn_02cac584(void* p) { return false; }

extern "C" bool fn_02cac58c(void* p) { return false; }

extern "C" bool fn_02cac594(void* p) { return true; }

extern "C" void* fn_02cac5a0(void*, void*) { return 0; }

extern "C" int fn_02cac5a8(const void*) { return 0; }

extern "C" bool fn_02cac5b0(void* p) { return true; }

extern "C" void* fn_02cac5b8(const void*) { return 0; }

extern "C" bool fn_02cac5c0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cac5d4(void*) {}

extern "C" void* fn_02cac5d8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cac5e0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ffa0, data_10491040, data_101d329c, Pointer,
                            data_1048999c, data_104899a0, data_101d328c, Pointer, data_10487130,
                            data_10487158, data_101d326c, Token, data_10485ed4, data_10486d3c,
                            data_101d325c, Token, data_10485ed0, data_10486d38, data_101d324c);

extern "C" bool fn_02cac5e8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
