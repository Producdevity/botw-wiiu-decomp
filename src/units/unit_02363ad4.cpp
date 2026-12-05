#include "botw/ghs_intrinsics.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0208c118(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0378da14(void* handle);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0378da14((char*)object + 0x80);
        fn_0208c118(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_02363434(void* object, unsigned flags) { destroy(object, flags); }

extern "C" void fn_0208d024(void* context);

extern "C" void fn_0236370c(void* context);

extern "C" void fn_0236389c(void* context) {
    __schedule_barrier();
    fn_0208d024(context);
    fn_0236370c(context);
}

extern "C" bool fn_02363b28(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02363b6c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02363b78(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02363b84(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02363b90(void* p) { return false; }

extern "C" bool fn_02363b98(void* p) { return false; }

extern "C" bool fn_02363ba0(void* p) { return true; }

extern "C" bool fn_02363ba8(void* p) { return false; }

extern "C" bool fn_02363bb0(void* p) { return false; }

extern "C" bool fn_02363bb8(void* p) { return true; }

extern "C" void* fn_02363bc4(void*, void*) { return 0; }

extern "C" int fn_02363bcc(const void*) { return 0; }

extern "C" bool fn_02363bd4(void* p) { return true; }

extern "C" void* fn_02363bdc(const void*) { return 0; }

extern "C" bool fn_02363be4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02363bf8(void*) {}

extern "C" void* fn_02363bfc(const void*, unsigned int) { return 0; }

extern "C" bool fn_02363ee0(void*, const void*) { return true; }

extern "C" void* fn_02363ee8(void* p) { return (char*)p + 16; }

extern "C" const float data_1008fe80;

extern "C" const float data_1008fea8;

extern "C" float fn_02363f40(float x) {
    return data_1008fe80 + ((x - data_1008fe80) * (x - data_1008fe80) + data_1008fea8);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a144, data_1048a148, data_1008fe60, Pointer,
                            data_10487128, data_10487124, data_1008fe38, Pointer, data_10485ed4,
                            data_10486d3c, data_1008fe10, Pointer, data_10485ed0, data_10486d38,
                            data_1008fe00);

extern "C" bool fn_02363f60(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
