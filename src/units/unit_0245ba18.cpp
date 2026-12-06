#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02b257f8(void* object, unsigned flags);

extern "C" void fn_02b61568(void* object, unsigned flags);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void* object, unsigned flags);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_02b257f8((char*)object + 76, 2U);
        fn_02b61568((char*)object + 68, 2U);
        fn_030eb73c((char*)object + 4, 2);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_0245a92c(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_0245a998(void* p) { return true; }

extern "C" void fn_0245af14(void*, float, float);

extern "C" void fn_030b3e24(void*, void*);

extern "C" float data_100ba958;

extern "C" void fn_0245b0c0(void* object, void* other) {
    struct {
        float value;
    } local;

    local.value = data_100ba958;
    fn_030b3e24(&local.value, other);
    fn_0245af14(object, local.value, ((float*)other)[2]);
}

typedef float f32;

extern "C" void fn_0245b118(void*, void*);

extern "C" void fn_02b744a0(void*, float);

namespace {
struct FloatPointerSource {
    char unknown_0[0x18];
    float* value;
};
} // namespace

extern "C" void fn_0245b62c(void* object, void* target) {
    fn_0245b118(object, target);
    fn_02b744a0(target, *static_cast<FloatPointerSource*>(object)->value);
}

extern "C" void fn_0245b674(void*, void*);

extern "C" void fn_0245b9d0(void* object, void* target) {
    fn_0245b674(object, target);
    fn_02b744a0(target, *static_cast<FloatPointerSource*>(object)->value);
}

extern "C" bool fn_0245ba6c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0245ba78(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0245ba84(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0245ba90(void* p) { return false; }

extern "C" bool fn_0245ba98(void* p) { return false; }

extern "C" bool fn_0245baa0(void* p) { return true; }

extern "C" bool fn_0245baa8(void* p) { return false; }

extern "C" bool fn_0245bab0(void* p) { return false; }

extern "C" bool fn_0245bab8(void* p) { return true; }

extern "C" void* fn_0245bac4(void*, void*) { return 0; }

extern "C" int fn_0245bacc(const void*) { return 0; }

extern "C" bool fn_0245bad4(void* p) { return true; }

extern "C" void* fn_0245badc(const void*) { return 0; }

extern "C" bool fn_0245bae4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0245baf8(void*) {}

extern "C" void* fn_0245bafc(const void*, unsigned int) { return 0; }

extern "C" bool fn_0245bb04(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048af2c, data_1048af30, data_100ba948, Token,
                            data_10485ed4, data_10486d3c, data_100ba938, Token, data_10485ed0,
                            data_10486d38, data_100ba928);

extern "C" bool fn_0245bb0c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
