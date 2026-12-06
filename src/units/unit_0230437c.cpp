#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02302330(void* object, unsigned flags);

extern "C" void fn_02303d00(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02302330, 0, 0>(object, release_flags);
}

extern "C" void fn_0230274c(void*);

extern "C" void fn_02b7f998(float*, void*);

extern "C" float fn_03c6fcf0(const float*);

namespace {
struct Owner {
    char unknown_0[0x268];
    float value_268[1];
};

struct OwnerFloatState {
    Owner* owner;
    char unknown_4[0x124];
    float value_128[9];
    float value_14c;
};
} // namespace

extern "C" void fn_02303d58(void* object) {
    OwnerFloatState* view = static_cast<OwnerFloatState*>(object);
    fn_0230274c(object);
    fn_02b7f998(view->value_128, view->owner);
    view->value_14c = fn_03c6fcf0(view->owner->value_268);
}

extern "C" bool fn_023043d0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02304414(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02304420(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0230442c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02304438(void* p) { return false; }

extern "C" bool fn_02304440(void* p) { return false; }

extern "C" bool fn_02304448(void* p) { return true; }

extern "C" bool fn_02304450(void* p) { return false; }

extern "C" bool fn_02304458(void* p) { return true; }

extern "C" void* fn_02304464(void*, void*) { return 0; }

extern "C" int fn_0230446c(const void*) { return 0; }

extern "C" bool fn_02304474(void* p) { return true; }

extern "C" void* fn_0230447c(const void*) { return 0; }

extern "C" bool fn_02304484(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02304498(void*) {}

extern "C" void* fn_0230449c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02304634(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489b8c, data_10489b88, data_1007ed28, Pointer,
                            data_10489b84, data_10489b80, data_1007ed18, Pointer, data_10485ed4,
                            data_10486d3c, data_1007ed08, Pointer, data_10485ed0, data_10486d38,
                            data_1007ecf8);

extern "C" bool fn_0230463c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
