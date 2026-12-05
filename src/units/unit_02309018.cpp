#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02308cd4(void* p) { return true; }

typedef int s32;

extern "C" void fn_023067f8(void*);

extern "C" void fn_02b61634(void*, void*, void*);

extern "C" void* fn_037966a8(void*);

namespace {
struct Component {
    void* owner;
    unsigned char padding_4[0x80];
    unsigned char listener[4];
};
} // namespace

extern "C" void fn_02308cdc(void** object_slot) {
    Component* component = (Component*)object_slot;
    fn_023067f8(object_slot);
    void* target = fn_037966a8(*object_slot);
    s32 mode = 3;
    fn_02b61634(component->listener, target, &mode);
}

extern "C" void* fn_037966a8(void* object);

extern "C" void fn_02b616bc(void* destination, void* source);

extern "C" void fn_02306cb8(void* object);

extern "C" void fn_02308d2c(void* p) {
    void* value = fn_037966a8(*(void**)p);
    fn_02b616bc((char*)p + 132, value);
    fn_02306cb8(p);
}

extern "C" bool fn_0230906c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02309078(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02309084(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02309090(void* p) { return false; }

extern "C" bool fn_02309098(void* p) { return false; }

extern "C" bool fn_023090a0(void* p) { return true; }

extern "C" bool fn_023090a8(void* p) { return false; }

extern "C" bool fn_023090b0(void* p) { return false; }

extern "C" bool fn_023090b8(void* p) { return true; }

extern "C" void* fn_023090c4(void*, void*) { return 0; }

extern "C" int fn_023090cc(const void*) { return 0; }

extern "C" bool fn_023090d4(void* p) { return true; }

extern "C" void* fn_023090dc(const void*) { return 0; }

extern "C" bool fn_023090e4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023090f8(void*) {}

extern "C" void* fn_023090fc(const void*, unsigned int) { return 0; }

extern "C" bool fn_02309104(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10489c08, data_10489c0c, data_1008071c, Pointer,
                            data_10489128, data_1048912c, data_1008070c, Pointer, data_10487130,
                            data_10487158, data_100806fc, Token, data_10485ed4, data_10486d3c,
                            data_100806ec, Token, data_10485ed0, data_10486d38, data_100806dc);

extern "C" bool fn_0230910c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
