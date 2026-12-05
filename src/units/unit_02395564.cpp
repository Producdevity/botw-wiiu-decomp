#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02b540a8(void*, void*);

extern "C" void fn_02b541ac(void*, int, int);

namespace {
struct Holder {
    void* target;
    unsigned char padding_4[0x60];
    unsigned char member[1];
};
} // namespace

extern "C" void fn_02395348(void** object) {
    Holder* self = reinterpret_cast<Holder*>(object);
    void* target = self->target;
    fn_02b540a8(target, self->member);
    fn_02b541ac(target, 1, 8);
}

typedef int s32;

extern "C" int fn_022bfb50(void*);

extern "C" int fn_0344a464(void*);

extern "C" int fn_03794838(void*, void*, void*);

extern "C" void* fn_037966a8(void*);

extern "C" s32 fn_023954e0(void** object_slot) {
    void* target;

    if ((fn_03794838(object_slot, 0, 0) != 0) &&
        ((fn_022bfb50(object_slot) != 0) ||
         ((target = fn_037966a8(*object_slot), (target != 0)) && (fn_0344a464(target) == 0)))) {
        return 1;
    }
    return 0;
}

extern "C" bool fn_023957ac(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_023957f0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023957fc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02395808(void* p) { return false; }

extern "C" bool fn_02395810(void* p) { return false; }

extern "C" bool fn_02395818(void* p) { return true; }

extern "C" bool fn_02395820(void* p) { return false; }

extern "C" bool fn_02395828(void* p) { return true; }

extern "C" void* fn_02395834(void*, void*) { return 0; }

extern "C" int fn_0239583c(const void*) { return 0; }

extern "C" bool fn_02395844(void* p) { return true; }

extern "C" void* fn_0239584c(const void*) { return 0; }

extern "C" bool fn_02395854(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02395868(void*) {}

extern "C" void* fn_0239586c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02395a04(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a3cc, data_1048a3d0, data_10097b40, Pointer,
                            data_10489024, data_10489028, data_10097ae0, Pointer, data_10485ed4,
                            data_10486d3c, data_10097aa8, Pointer, data_10485ed0, data_10486d38,
                            data_10097a98);

extern "C" bool fn_02395a0c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
