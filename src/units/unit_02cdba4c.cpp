#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cdb3e8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02cdb43c(const unsigned char*) { return false; }

extern "C" bool fn_02cdb500(void* p) { return true; }

extern "C" bool fn_02cdbc74(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cdbc80(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cdbc8c(void* p) { return false; }

extern "C" bool fn_02cdbc94(void* p) { return false; }

extern "C" bool fn_02cdbc9c(void* p) { return true; }

extern "C" bool fn_02cdbca8(void* p) { return false; }

extern "C" bool fn_02cdbcb0(void* p) { return false; }

extern "C" bool fn_02cdbcb8(void* p) { return true; }

extern "C" void* fn_02cdbcc4(void*, void*) { return 0; }

extern "C" int fn_02cdbccc(const void*) { return 0; }

extern "C" bool fn_02cdbcd4(void* p) { return true; }

extern "C" void* fn_02cdbcdc(const void*) { return 0; }

extern "C" bool fn_02cdbce4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cdbcf8(void*) {}

extern "C" void* fn_02cdbcfc(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cdbd04(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10490040, data_104910dc, data_101d9408, Pointer,
                            data_1048999c, data_104899a0, data_101d93f8, Pointer, data_10487130,
                            data_10487158, data_101d93d8, Token, data_10485ed4, data_10486d3c,
                            data_101d93c8, Token, data_10485ed0, data_10486d38, data_101d93b8);

extern "C" bool fn_02cdbd0c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
