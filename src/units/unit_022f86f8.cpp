#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_022fc7a8(void* object, unsigned flags);

extern "C" void fn_022f82f4(void* object, unsigned flags) {
    teardown::destroy<fn_022fc7a8, 0, 0>(object, flags);
}

namespace {
struct Message {
    void* const* vtable;
};
struct MessageValueTarget {
    char unknown_0[72];
    int value_48;
};
} // namespace

extern "C" int fn_022f867c(void* object, void** message) {
    typedef unsigned int* (*GetId)(void**);
    typedef int* (*GetValue)(void**);
    if (*((GetId)((Message*)message)->vtable[9])(message) == 0x02000001U) {
        static_cast<MessageValueTarget*>(object)->value_48 =
            *reinterpret_cast<GetValue>(reinterpret_cast<Message*>(message)->vtable[11])(message);
    }
    return 1;
}

extern "C" unsigned data_104b6114;

extern "C" float data_104b6118;

extern "C" float data_104b611c;

extern "C" unsigned data_104b6120;

extern "C" const float data_1007cb88;

extern "C" const float data_1007cb8c;

extern "C" void fn_022f86f8() {
    data_104b6114 = 0;
    data_104b6118 = data_1007cb88;
    data_104b611c = data_1007cb8c;
    data_104b6120 = 0x8004efu;
}

extern "C" bool fn_022f8738(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022f8744(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022f8750(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022f875c(void* p) { return false; }

extern "C" bool fn_022f8764(void* p) { return false; }

extern "C" bool fn_022f876c(void* p) { return true; }

extern "C" bool fn_022f8774(void* p) { return false; }

extern "C" bool fn_022f877c(void* p) { return true; }

extern "C" void* fn_022f8788(void*, void*) { return 0; }

extern "C" int fn_022f8790(const void*) { return 0; }

extern "C" bool fn_022f8798(void* p) { return true; }

extern "C" void* fn_022f87a0(const void*) { return 0; }

extern "C" bool fn_022f87a8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022f87bc(void*) {}

extern "C" void* fn_022f87c0(const void*, unsigned int) { return 0; }

extern "C" bool fn_022f87c8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489ae4, data_10489ae8, data_1007cb38, Pointer,
                            data_10489adc, data_10489ae0, data_1007cb28, Pointer, data_10485ed4,
                            data_10486d3c, data_1007cb18, Pointer, data_10485ed0, data_10486d38,
                            data_1007cb08);

extern "C" bool fn_022f87d0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
