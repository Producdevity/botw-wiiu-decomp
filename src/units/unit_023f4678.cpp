#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023f3c24(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_023f3c78(void* p) { return true; }

extern "C" bool fn_023f46ec(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023f46f8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023f4704(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023f4710(void* p) { return false; }

extern "C" bool fn_023f4718(void* p) { return false; }

extern "C" bool fn_023f4720(void* p) { return true; }

extern "C" bool fn_023f4728(void* p) { return false; }

extern "C" bool fn_023f4730(void* p) { return false; }

extern "C" bool fn_023f4738(void* p) { return true; }

extern "C" void* fn_023f4744(void*, void*) { return 0; }

extern "C" int fn_023f474c(const void*) { return 0; }

extern "C" bool fn_023f4754(void* p) { return true; }

extern "C" void* fn_023f475c(const void*) { return 0; }

extern "C" bool fn_023f4764(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023f4778(void*) {}

extern "C" void* fn_023f477c(const void*, unsigned int) { return 0; }

extern "C" bool fn_023f4784(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048a91c, data_1048a918, data_100a86e8, Pointer,
                            data_10487388, data_10487384, data_100a86d8, Pointer, data_10487130,
                            data_10487158, data_100a86c8, Token, data_10485ed4, data_10486d3c,
                            data_100a86b8, Token, data_10485ed0, data_10486d38, data_100a86a8);

extern "C" bool fn_023f478c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
