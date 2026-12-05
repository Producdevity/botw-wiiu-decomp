#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_021e8910(void*, const void*);

extern "C" unsigned char data_1004c7ac[];

extern "C" void* fn_021e8e8c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_021e8910(storage, a);
    *(const void**)((char*)storage + 12) = data_1004c7ac;
    *(unsigned*)((char*)storage + 28) = 0;
    return storage;
}

extern "C" void fn_021e89ac(void* object, unsigned flags);

extern "C" void fn_021e8ef8(void* object, unsigned flags) {
    teardown::destroy<fn_021e89ac, 0, 0>(object, flags);
}

extern "C" bool fn_021e9298(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_021e92dc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021e92e8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021e92f4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021e9300(void*) { return false; }

extern "C" bool fn_021e9308(void*) { return false; }

extern "C" bool fn_021e9310(void* p) { return true; }

extern "C" bool fn_021e9318(void* p) { return false; }

extern "C" bool fn_021e9320(void* p) { return false; }

extern "C" bool fn_021e9328(void*) { return true; }

extern "C" void fn_021e9330(void*) {}

extern "C" void* fn_021e9334(void*, void*) { return 0; }

extern "C" int fn_021e933c(const void*) { return 0; }

extern "C" bool fn_021e9344(void*, void*, void*) { return true; }

extern "C" void* fn_021e934c(const void*) { return 0; }

extern "C" bool fn_021e9354(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021e9368(void*) {}

extern "C" void* fn_021e936c(const void*, unsigned int) { return 0; }

extern "C" bool fn_021e9504(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488860, data_1048885c, data_1004c778, Pointer,
                            data_10488854, data_10488858, data_1004c768, Pointer, data_10485ed4,
                            data_10486d3c, data_1004c758, Pointer, data_10485ed0, data_10486d38,
                            data_1004c748);

extern "C" bool fn_021e950c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
