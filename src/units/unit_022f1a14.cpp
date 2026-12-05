#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_022f181c(void* context);

extern "C" void fn_0213ef70(void* context);

extern "C" void fn_022f18c4(void* context) {
    __schedule_barrier();
    fn_022f181c(context);
    fn_0213ef70(context);
}

extern "C" bool fn_022f1c5c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022f1c68(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022f1c74(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022f1c80(void* p) { return false; }

extern "C" bool fn_022f1c88(void* p) { return false; }

extern "C" bool fn_022f1c90(void* p) { return true; }

extern "C" bool fn_022f1c98(void* p) { return false; }

extern "C" bool fn_022f1ca0(void* p) { return false; }

extern "C" bool fn_022f1ca8(void* p) { return true; }

extern "C" void* fn_022f1cb4(void*, void*) { return 0; }

extern "C" int fn_022f1cbc(const void*) { return 0; }

extern "C" bool fn_022f1cc4(void* p) { return true; }

extern "C" void* fn_022f1ccc(const void*) { return 0; }

extern "C" bool fn_022f1cd4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022f1ce8(void*) {}

extern "C" void* fn_022f1cec(const void*, unsigned int) { return 0; }

extern "C" bool fn_022f1cf4(void*, const void*) { return true; }

extern "C" unsigned fn_022f1cfc(void* p) { return *(unsigned*)(*(char**)((char*)p + 24) + 0); }

extern "C" unsigned fn_022f1d08(void* p) { return *(unsigned*)(*(char**)((char*)p + 28) + 0); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10489a24, data_10489a20, data_1007b6e4, Pointer,
                            data_10487c40, data_10487c44, data_1007b6b4, Pointer, data_10487c38,
                            data_10487c3c, data_1007b6a4, Token, data_10485ed4, data_10486d3c,
                            data_1007b694, Token, data_10485ed0, data_10486d38, data_1007b684);

extern "C" bool fn_022f1d14(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
