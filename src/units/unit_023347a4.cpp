#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_100877ec;

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02333c3c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(72);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = &data_100877ec;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned char*)((char*)storage + 20) = 0;
    *(unsigned char*)((char*)storage + 21) = 0;
    if (!((char*)storage + 24))
        fn_0308e578(48);
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02333cc0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023347f8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_0233483c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02334848(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02334854(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02334860(void* p) { return false; }

extern "C" bool fn_02334868(void* p) { return false; }

extern "C" bool fn_02334870(void* p) { return true; }

extern "C" bool fn_02334878(void* p) { return true; }

extern "C" bool fn_02334880(void* p) { return false; }

extern "C" bool fn_02334888(void* p) { return false; }

extern "C" bool fn_02334890(void* p) { return true; }

extern "C" void* fn_0233489c(void*, void*) { return 0; }

extern "C" int fn_023348a4(const void*) { return 0; }

extern "C" bool fn_023348ac(void* p) { return true; }

extern "C" void* fn_023348b4(const void*) { return 0; }

extern "C" bool fn_023348bc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023348d0(void*) {}

extern "C" void* fn_023348d4(const void*, unsigned int) { return 0; }

extern "C" bool fn_02334a6c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489eac, data_10489eb0, data_10087748, Token,
                            data_10485ed4, data_10486d3c, data_10087738, Token, data_10485ed0,
                            data_10486d38, data_10087728);

extern "C" bool fn_02334a74(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
