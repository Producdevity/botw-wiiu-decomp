#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02424f88(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02424aac(void*, const void*);

extern "C" unsigned char data_100b1604[];

extern "C" void* fn_02424fdc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(52);
        if (!storage)
            return storage;
    }
    fn_02424aac(storage, arg);
    *(const void**)((char*)storage + 12) = data_100b1604;
    return storage;
}

extern "C" bool fn_02425060(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0242506c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02425078(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02425084(void*) { return false; }

extern "C" bool fn_0242508c(void*) { return false; }

extern "C" bool fn_02425094(void* p) { return true; }

extern "C" bool fn_0242509c(void* p) { return false; }

extern "C" bool fn_024250a4(void* p) { return false; }

extern "C" bool fn_024250ac(void*) { return true; }

extern "C" void fn_024250b4(void*) {}

extern "C" void* fn_024250b8(void*, void*) { return 0; }

extern "C" int fn_024250c0(const void*) { return 0; }

extern "C" bool fn_024250c8(void*, void*, void*) { return true; }

extern "C" void* fn_024250d0(const void*) { return 0; }

extern "C" bool fn_024250d8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_024250ec(void*) {}

extern "C" void* fn_024250f0(const void*, unsigned int) { return 0; }

extern "C" bool fn_024250f8(void*, const void*) { return true; }

extern "C" void fn_02425280(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_024264c8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_0242650c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02426550(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02426594(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024265a0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_024265ac(void* p) { return false; }

extern "C" bool fn_024265b4(void* p) { return false; }

extern "C" bool fn_024265bc(void* p) { return true; }

extern "C" bool fn_024265c4(void* p) { return true; }

extern "C" bool fn_024265cc(void* p) { return false; }

extern "C" bool fn_024265d4(void* p) { return false; }

extern "C" bool fn_024265dc(void* p) { return true; }

extern "C" void* fn_024265e8(void*, void*) { return 0; }

extern "C" int fn_024265f0(const void*) { return 0; }

extern "C" bool fn_024265f8(void* p) { return true; }

extern "C" void* fn_02426600(const void*) { return 0; }

extern "C" bool fn_02426608(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0242661c(void*) {}

extern "C" void* fn_02426620(const void*, unsigned int) { return 0; }

extern "C" bool fn_02426ad8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048729c, data_104872a0, data_100b1768, Pointer,
                            data_10487130, data_10487158, data_100b1730, Pointer, data_10485ed4,
                            data_10486d3c, data_100b1720, Pointer, data_10485ed0, data_10486d38,
                            data_100b1710);

extern "C" bool fn_02426ae0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
