#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/ghs_intrinsics.h"

namespace {
struct FloatSettingsView {
    char unknown_0[104];
    float value_68;
    char unknown_6c[8];
    float value_74;
    char unknown_78[8];
    float value_80;
};
} // namespace

extern "C" float data_10090fe0;

extern "C" int fn_0236cb50();

extern "C" int fn_0236cc04(void* object) {
    FloatSettingsView* view = static_cast<FloatSettingsView*>(object);
    if (!(view->value_68 > data_10090fe0) || !(view->value_74 > data_10090fe0) ||
        !(view->value_80 > data_10090fe0) || (fn_0236cb50() != 0)) {
        return 1;
    }
    return 0;
}

extern "C" unsigned fn_0236cde0(void* p) { return *(unsigned*)(*(char**)((char*)p + 16) + 0); }

extern "C" bool fn_0236ce60(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0236ce6c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0236ce78(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0236ce84(void* p) { return false; }

extern "C" bool fn_0236ce8c(void* p) { return false; }

extern "C" bool fn_0236ce94(void* p) { return true; }

extern "C" bool fn_0236ce9c(void* p) { return false; }

extern "C" bool fn_0236cea4(void* p) { return false; }

extern "C" bool fn_0236ceac(void* p) { return true; }

extern "C" void* fn_0236ceb8(void*, void*) { return 0; }

extern "C" int fn_0236cec0(const void*) { return 0; }

extern "C" bool fn_0236cec8(void* p) { return true; }

extern "C" void* fn_0236ced0(const void*) { return 0; }

extern "C" bool fn_0236ced8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0236ceec(void*) {}

extern "C" void* fn_0236cef0(const void*, unsigned int) { return 0; }

extern "C" bool fn_0236cef8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3_IS(Chain, Pointer, data_10487b54, data_10488774, data_10090fd0, Pointer,
                               data_10487b50, data_10488778, data_10090fa0, Pointer, data_10485ecc,
                               data_10487120, data_10090f30);

extern "C" bool fn_0236cf78(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_0308e6d0(void*);

struct DualInterfaceObject;

extern "C" void fn_039883bc(DualInterfaceObject*, unsigned);

namespace {
inline void destroy(void* object, int flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_039883bc((DualInterfaceObject*)((char*)object + 0x1C), 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_0236d034(void* object, unsigned flags) { destroy(object, flags); }
