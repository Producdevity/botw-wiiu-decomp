#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

typedef unsigned char u8;

typedef int s32;

extern "C" void fn_020e4fa0(void*);

extern "C" void fn_020e50bc(void*);

namespace {
struct ByteFlagGate {
    char unknown_0[0xF1];
    u8 flag_f1;
};
} // namespace

extern "C" void fn_020e5140(void* object) {
    if (static_cast<ByteFlagGate*>(object)->flag_f1 == 0) {
        fn_020e4fa0(object);
    }
    fn_020e50bc(object);
}

extern "C" bool fn_020e7a00(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_020e7a44(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_020e7a88(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_020e7acc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_020e7b10(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020e7b1c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020e7b28(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020e7b34(void* p) { return false; }

extern "C" bool fn_020e7b3c(void* p) { return false; }

extern "C" bool fn_020e7b44(void* p) { return true; }

extern "C" bool fn_020e7b4c(void* p) { return true; }

extern "C" bool fn_020e7b54(void* p) { return false; }

extern "C" bool fn_020e7b5c(void* p) { return false; }

extern "C" bool fn_020e7b64(void* p) { return true; }

extern "C" void* fn_020e7b70(void*, void*) { return 0; }

extern "C" int fn_020e7b78(const void*) { return 0; }

extern "C" bool fn_020e7b80(void* p) { return true; }

extern "C" void* fn_020e7b88(const void*) { return 0; }

extern "C" bool fn_020e7b90(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020e7ba4(void*) {}

extern "C" void* fn_020e7ba8(const void*, unsigned int) { return 0; }

extern "C" bool fn_020e81f0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104876a4, data_104876a0, data_1001cb40, Token,
                            data_10485ed4, data_10486d3c, data_1001cb30, Token, data_10485ed0,
                            data_10486d38, data_1001cb20);

extern "C" bool fn_020e81f8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020e82b4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" const float data_1001cb18;

extern "C" float fn_020e8308(void* p) { return data_1001cb18; }

extern "C" bool fn_020e8314(void* p) { return false; }

extern "C" void fn_020e8320(void* p, float* out) {
    const char* q = (const char*)p;
    out[0] = *(const float*)(q + 148);
    out[1] = *(const float*)(q + 152);
    out[2] = *(const float*)(q + 156);
}

extern "C" const float data_1001cbb0;

extern "C" float fn_020e833c(void* p) { return data_1001cbb0; }
