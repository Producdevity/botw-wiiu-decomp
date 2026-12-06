#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

struct HandleSlot {
    void* target;
    int index;
    bool active;
};

extern "C" HandleSlot* fn_0378dca0(HandleSlot* storage);

extern "C" void fn_02bd63f4(void*, HandleSlot*);

extern "C" bool fn_0378dacc(void*, void*);

extern "C" void fn_0378dc60(int, int);

extern "C" void fn_0378da14(void* handle);

namespace {
struct ChangeTrackedSlotOwner {
    char unknown_0[0x104];
    HandleSlot slot;
};
} // namespace

extern "C" bool fn_02bd6408(void* self) {
    HandleSlot current;
    fn_0378dca0(&current);
    fn_02bd63f4(self, &current);
    bool changed = !fn_0378dacc(&static_cast<ChangeTrackedSlotOwner*>(self)->slot, &current);
    fn_0378dc60(reinterpret_cast<int>(&static_cast<ChangeTrackedSlotOwner*>(self)->slot),
                reinterpret_cast<int>(&current));
    fn_0378da14(&current);
    return changed;
}

extern "C" bool fn_02bd84c0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02bd84cc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02bd84d8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02bd84e4(void* p) { return false; }

extern "C" bool fn_02bd84ec(void* p) { return false; }

extern "C" bool fn_02bd84f4(void* p) { return true; }

extern "C" bool fn_02bd84fc(void* p) { return false; }

extern "C" bool fn_02bd8504(void* p) { return false; }

extern "C" bool fn_02bd850c(void* p) { return true; }

extern "C" void* fn_02bd8518(void*, void*) { return 0; }

extern "C" int fn_02bd8520(const void*) { return 0; }

extern "C" bool fn_02bd8528(void* p) { return true; }

extern "C" void* fn_02bd8530(const void*) { return 0; }

extern "C" bool fn_02bd8538(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02bd854c(void*) {}

extern "C" void* fn_02bd8550(const void*, unsigned int) { return 0; }

extern "C" bool fn_02bd8558(void*, const void*) { return true; }

extern "C" bool fn_02bd8560(void* p) { return true; }

extern "C" bool fn_02bd856c(void* p) { return false; }

extern "C" bool fn_02bd8574(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048fca8, data_104905fc, data_101ba830, Pointer,
                            data_1048fbdc, data_10490534, data_101ba820, Pointer, data_10485ed4,
                            data_10486d3c, data_101ba800, Pointer, data_10485ed0, data_10486d38,
                            data_101ba7f0);

extern "C" bool fn_02bd857c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
