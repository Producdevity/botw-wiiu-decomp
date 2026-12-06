#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02ba8b9c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02b8f3fc(void*, const void*);

extern "C" unsigned char data_101b5298[];

extern "C" unsigned char data_101b5410[];

extern "C" void* fn_02ba8bf0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02b8f3fc(storage, a);
    *(const void**)((char*)storage + 12) = data_101b5298;
    *(const void**)((char*)storage + 20) = data_101b5410;
    return storage;
}

extern "C" void* fn_02c0378c(void* holder);

extern "C" void fn_02c097f4(void);

namespace {
struct VTable {
    void* unknown_0[87];
    int (*callback)(void*);
};

struct HolderCallbackTarget {
    char unknown_0[0xC];
    VTable* vtable;
    char holder[1];
};
} // namespace

extern "C" void fn_02ba8c70(void* object, void* unused) {
    VTable* vtable;
    if (fn_02c0378c(static_cast<HolderCallbackTarget*>(object)->holder) != 0) {
        fn_02c097f4();
    }
    (vtable = static_cast<HolderCallbackTarget*>(object)->vtable)->callback(object);
}

extern "C" bool fn_02ba8de4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02ba8df0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02ba8dfc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02ba8e08(void* p) { return false; }

extern "C" bool fn_02ba8e10(void* p) { return false; }

extern "C" bool fn_02ba8e18(void* p) { return true; }

extern "C" bool fn_02ba8e20(void* p) { return false; }

extern "C" bool fn_02ba8e28(void* p) { return false; }

extern "C" bool fn_02ba8e30(void* p) { return true; }

extern "C" void* fn_02ba8e3c(void*, void*) { return 0; }

extern "C" int fn_02ba8e44(const void*) { return 0; }

extern "C" bool fn_02ba8e4c(void* p) { return true; }

extern "C" void* fn_02ba8e54(const void*) { return 0; }

extern "C" bool fn_02ba8e5c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02ba8e70(void*) {}

extern "C" void* fn_02ba8e74(const void*, unsigned int) { return 0; }

extern "C" bool fn_02ba8e7c(void*, const void*) { return true; }

extern "C" bool fn_02ba8e84(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048fbf8, data_10490558, data_101b5280, Pointer,
                            data_1048fbdc, data_10490534, data_101b5270, Pointer, data_10485ed4,
                            data_10486d3c, data_101b5260, Pointer, data_10485ed0, data_10486d38,
                            data_101b5250);

extern "C" bool fn_02ba8e8c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
