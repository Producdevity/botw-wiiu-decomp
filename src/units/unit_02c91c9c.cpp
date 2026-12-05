#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c915f0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02c91644(void* p) { return *((unsigned char*)p + 16); }

extern "C" void fn_02c9164c(void*) {}

extern "C" void fn_02d4b3d4(void* owner, int value);

extern "C" int fn_02d940fc(void* owner);

extern "C" void fn_02c91b74(void** object) {
    if (fn_02d940fc(*object) != 0) {
        fn_02d4b3d4(*object, 1);
    }
    *(unsigned*)((char*)*object + 0x840) &= 0xFFFFFEFF;
}

extern "C" bool fn_02c91ec4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c91ed0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c91edc(void* p) { return false; }

extern "C" bool fn_02c91ee4(void* p) { return false; }

extern "C" bool fn_02c91eec(void* p) { return true; }

extern "C" bool fn_02c91ef4(void* p) { return true; }

extern "C" bool fn_02c91efc(void* p) { return false; }

extern "C" bool fn_02c91f04(void* p) { return false; }

extern "C" bool fn_02c91f0c(void* p) { return true; }

extern "C" void* fn_02c91f18(void*, void*) { return 0; }

extern "C" int fn_02c91f20(const void*) { return 0; }

extern "C" bool fn_02c91f28(void* p) { return true; }

extern "C" void* fn_02c91f30(const void*) { return 0; }

extern "C" bool fn_02c91f38(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c91f4c(void*) {}

extern "C" void* fn_02c91f50(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c91f58(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ff18, data_10490fb8, data_101cf574, Pointer,
                            data_1048999c, data_104899a0, data_101cf564, Pointer, data_10487130,
                            data_10487158, data_101cf544, Token, data_10485ed4, data_10486d3c,
                            data_101cf534, Token, data_10485ed0, data_10486d38, data_101cf524);

extern "C" bool fn_02c91f60(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
