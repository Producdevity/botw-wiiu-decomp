#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_021019f4(float* values, float value) { values[22] = value; }

namespace {
struct State {
    unsigned char value;
};
struct StateHolder {
    unsigned char unknown_0[80];
    State* state;
};
} // namespace

extern "C" void fn_02101b3c(StateHolder* object, unsigned char value) {
    if (object->state)
        object->state->value = value;
}

extern "C" bool fn_021038c0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021038cc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021038d8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021038e4(void* p) { return false; }

extern "C" bool fn_021038ec(void* p) { return false; }

extern "C" bool fn_021038f4(void* p) { return true; }

extern "C" bool fn_021038fc(void* p) { return false; }

extern "C" bool fn_02103904(void* p) { return false; }

extern "C" bool fn_0210390c(void* p) { return true; }

extern "C" void* fn_02103918(void*, void*) { return 0; }

extern "C" int fn_02103920(const void*) { return 0; }

extern "C" bool fn_02103928(void* p) { return true; }

extern "C" void* fn_02103930(const void*) { return 0; }

extern "C" bool fn_02103938(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0210394c(void*) {}

extern "C" void* fn_02103950(const void*, unsigned int) { return 0; }

extern "C" bool fn_02103958(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048784c, data_10487850, data_10021404, Token,
                            data_10485ed4, data_10486d3c, data_100213e4, Token, data_10485ed0,
                            data_10486d38, data_100213d4);

extern "C" bool fn_02103960(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
