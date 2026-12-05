#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02195824(void*);

extern "C" void fn_03177734(void*, void*);

namespace {
struct Target {
    char padding_0[0x388];
    void* component;
};
struct Holder {
    Target* target;
};
} // namespace

extern "C" void fn_0227e5ac(void** object) {
    void* component;

    fn_02195824(object);
    component = ((Holder*)object)->target->component;
    if (component != 0) {
        fn_03177734(component, (char*)object + 0x98);
    }
}

extern "C" bool fn_0227e8d4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0227e8e0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0227e8ec(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0227e8f8(void* p) { return false; }

extern "C" bool fn_0227e900(void* p) { return true; }

extern "C" bool fn_0227e908(void* p) { return false; }

extern "C" bool fn_0227e910(void* p) { return false; }

extern "C" bool fn_0227e918(void* p) { return true; }

extern "C" void* fn_0227e920(void*, void*) { return 0; }

extern "C" int fn_0227e928(const void*) { return 0; }

extern "C" bool fn_0227e930(void* p) { return true; }

extern "C" void* fn_0227e938(const void*) { return 0; }

extern "C" bool fn_0227e940(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0227e954(void*) {}

extern "C" void* fn_0227e958(const void*, unsigned int) { return 0; }

extern "C" bool fn_0227e960(void*, const void*) { return true; }

extern "C" unsigned char data_10549fec[];

extern "C" void* fn_0227ea48() { return data_10549fec; }

extern "C" void* fn_0227ea54() { return data_10549fec; }

extern "C" void* fn_0227ea60(void* p) { return (char*)p + 16; }

extern "C" bool fn_0227ea68(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN8(Chain, Token, data_10489418, data_1048941c, data_1006b8f8, Token,
                            data_10488284, data_10488288, data_1006b888, Token, data_10487af8,
                            data_10487afc, data_1006b878, Token, data_104876f0, data_104876f4,
                            data_1006b868, Token, data_10487388, data_10487384, data_1006b858,
                            Token, data_10487130, data_10487158, data_1006b848, Pointer,
                            data_10485ed4, data_10486d3c, data_1006b838, Token, data_10485ed0,
                            data_10486d38, data_1006b828);

extern "C" bool fn_0227ea70(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
