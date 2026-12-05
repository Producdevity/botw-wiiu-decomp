#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned fn_02422404(void* p) { return *(unsigned*)(*(char**)((char*)p + 16) + 0); }

extern "C" void fn_024211a0(void* object, unsigned flags);

extern "C" void fn_02422534(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_024211a0, 0, 0>(object, release_flags);
}

extern "C" unsigned fn_02422a2c(void* p) { return *(unsigned*)((char*)p + 92); }

extern "C" unsigned fn_02422a34(void* p) { return *(unsigned*)((char*)p + 92); }

extern "C" bool fn_02422a90(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02422ad4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02422ae0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02422aec(void* p) { return false; }

extern "C" bool fn_02422af4(void* p) { return false; }

extern "C" bool fn_02422afc(void* p) { return true; }

extern "C" bool fn_02422b04(void* p) { return false; }

extern "C" bool fn_02422b0c(void* p) { return false; }

extern "C" bool fn_02422b14(void* p) { return true; }

extern "C" void* fn_02422b20(void*, void*) { return 0; }

extern "C" int fn_02422b28(const void*) { return 0; }

extern "C" bool fn_02422b30(void* p) { return true; }

extern "C" void* fn_02422b38(const void*) { return 0; }

extern "C" bool fn_02422b40(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02422b54(void*) {}

extern "C" void* fn_02422b58(const void*, unsigned int) { return 0; }

extern "C" bool fn_02422cf0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048abd8, data_1048abd4, data_100b0b10, Pointer,
                            data_10487038, data_10487034, data_100b0b00, Pointer, data_10485ed4,
                            data_10486d3c, data_100b0af0, Pointer, data_10485ed0, data_10486d38,
                            data_100b0ae0);

extern "C" bool fn_02422d20(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
