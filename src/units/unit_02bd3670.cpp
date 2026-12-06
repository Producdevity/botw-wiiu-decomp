#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02bd0298(void* p, unsigned char mask) { *((unsigned char*)p + 0) &= ~mask; }

namespace {
struct InferredObject {
    unsigned char value;
};
} // namespace

extern "C" void fn_02bd04bc(InferredObject* object, unsigned int bits) {
    object->value = static_cast<unsigned char>(object->value | bits);
}

extern "C" bool fn_02bd05e8(void* p, unsigned mask) {
    unsigned char bits = mask;
    return (*(unsigned char*)((char*)p + 0) & bits) == 0;
}

extern "C" void fn_02bd0600(void* p) { *((unsigned char*)p + 427) = 4; }

extern "C" void fn_02bd0868(void* context);

extern "C" void fn_02bd09c4(void* context);

extern "C" void fn_02bd09cc(void* context) {
    __schedule_barrier();
    fn_02bd0868(context);
    fn_02bd09c4(context);
}

extern "C" void fn_02bd0a00(void* object) {
    float value = *(float*)((char*)object + 100);
    *(float*)((char*)object + 120) = *(float*)((char*)object + 96);
    *(float*)((char*)object + 124) = value;
}

extern "C" void fn_02bd0a14(void*, void*, float);

namespace {
struct ScalarStepState {
    char unknown_0[0x6C];
    char field_6c[4];
    float value_70;
    char unknown_74[4];
    float value_78;
    float value_7c;
};
} // namespace

extern "C" void fn_02bd0d34(void* object) {
    fn_02bd0a14(object, static_cast<ScalarStepState*>(object)->field_6c,
                static_cast<ScalarStepState*>(object)->value_78);
    static_cast<ScalarStepState*>(object)->value_70 =
        static_cast<ScalarStepState*>(object)->value_70 +
        static_cast<ScalarStepState*>(object)->value_7c;
}

extern "C" void fn_02bd09cc(void*);

extern "C" void fn_02bd0aec(void*);

extern "C" void fn_02bd0d34(void*);

extern "C" void fn_02bd17f4(void*);

extern "C" void fn_02bd18cc(void* object) {
    fn_02bd09cc(object);
    fn_02bd17f4(object);
    fn_02bd0aec(object);
    fn_02bd0d34(object);
}

extern "C" void fn_02bd2750(void* self, void* layout);

extern "C" void fn_02bd2818(char* self) { fn_02bd2750(self, self + 188); }

extern "C" bool fn_02bd3954(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02bd3960(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02bd396c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02bd3978(void* p) { return false; }

extern "C" bool fn_02bd3980(void* p) { return false; }

extern "C" bool fn_02bd3988(void* p) { return true; }

extern "C" bool fn_02bd3990(void* p) { return false; }

extern "C" bool fn_02bd3998(void* p) { return false; }

extern "C" bool fn_02bd39a0(void* p) { return true; }

extern "C" void* fn_02bd39ac(void*, void*) { return 0; }

extern "C" int fn_02bd39b4(const void*) { return 0; }

extern "C" bool fn_02bd39bc(void* p) { return true; }

extern "C" void* fn_02bd39c4(const void*) { return 0; }

extern "C" bool fn_02bd39cc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02bd39e0(void*) {}

extern "C" void* fn_02bd39e4(const void*, unsigned int) { return 0; }

extern "C" bool fn_02bd39ec(void*, const void*) { return true; }

extern "C" bool fn_02bd39f4(void* p) { return true; }

extern "C" bool fn_02bd3a00(void* p) { return false; }

extern "C" bool fn_02bd3a08(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048fc84, data_104905e8, data_101b9d80, Pointer,
                            data_1048fbdc, data_10490534, data_101b9d70, Pointer, data_10485ed4,
                            data_10486d3c, data_101b9d50, Pointer, data_10485ed0, data_10486d38,
                            data_101b9d40);

extern "C" bool fn_02bd3a10(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
