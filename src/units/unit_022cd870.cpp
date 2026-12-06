#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" float data_10076b68;

extern "C" unsigned char data_10076b6c[];

extern "C" void fn_0294f720(void*, int, void*);

extern "C" void fn_02b7f998(float* matrix, void* actor);

extern "C" void fn_037946f0(void*, int, int, int, int, float);

namespace {
struct ActorMatrixOwner {
    void* actor;
    char unknown_4[0x28];
    char block_2c[0x24];
    float matrix[9];
    int value_74;
};
} // namespace

extern "C" void fn_022cce74(void* object) {
    ActorMatrixOwner* self = reinterpret_cast<ActorMatrixOwner*>(object);
    fn_02b7f998(self->matrix, self->actor);
    self->value_74 = 0;
    fn_037946f0(object, reinterpret_cast<int>(data_10076b6c), 0, 0, 0, data_10076b68);
    fn_0294f720(self->actor, 4, self->block_2c);
}

extern "C" bool fn_022cd8c4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_022cd908(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022cd914(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022cd920(void* p) { return false; }

extern "C" bool fn_022cd928(void* p) { return false; }

extern "C" bool fn_022cd930(void* p) { return true; }

extern "C" bool fn_022cd938(void* p) { return true; }

extern "C" bool fn_022cd940(void* p) { return false; }

extern "C" bool fn_022cd948(void* p) { return false; }

extern "C" bool fn_022cd950(void* p) { return true; }

extern "C" void* fn_022cd95c(void*, void*) { return 0; }

extern "C" int fn_022cd964(const void*) { return 0; }

extern "C" bool fn_022cd96c(void* p) { return true; }

extern "C" void* fn_022cd974(const void*) { return 0; }

extern "C" bool fn_022cd97c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022cd990(void*) {}

extern "C" void* fn_022cd994(const void*, unsigned int) { return 0; }

extern "C" bool fn_022cdb2c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104898b0, data_104898ac, data_10076b58, Pointer,
                            data_10487130, data_10487158, data_10076b20, Pointer, data_10485ed4,
                            data_10486d3c, data_10076b10, Pointer, data_10485ed0, data_10486d38,
                            data_10076b00);

extern "C" bool fn_022cdb34(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" bool fn_022cdc30(const unsigned char*) { return false; }
