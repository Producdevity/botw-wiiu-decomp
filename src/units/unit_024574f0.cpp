#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100ba178[];

extern "C" void* fn_0245700c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_100ba178;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0245707c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_024570d0(void*, void*) { return true; }

extern "C" void fn_02457288(void*) {}

extern "C" bool fn_02457544(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02457588(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02457594(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024575a0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_024575ac(void*) { return false; }

extern "C" bool fn_024575b4(void*) { return false; }

extern "C" bool fn_024575bc(void* p) { return true; }

extern "C" bool fn_024575c4(void* p) { return false; }

extern "C" bool fn_024575cc(void* p) { return false; }

extern "C" bool fn_024575d4(void*) { return true; }

extern "C" void fn_024575dc(void*) {}

extern "C" void* fn_024575e0(void*, void*) { return 0; }

extern "C" int fn_024575e8(const void*) { return 0; }

extern "C" bool fn_024575f0(void*, void*, void*) { return true; }

extern "C" void* fn_024575f8(const void*) { return 0; }

extern "C" bool fn_02457600(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02457614(void*) {}

extern "C" void* fn_02457618(const void*, unsigned int) { return 0; }

extern "C" bool fn_024577b0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048af00, data_1048aefc, data_100ba138, Token,
                            data_10485ed4, data_10486d3c, data_100ba128, Token, data_10485ed0,
                            data_10486d38, data_100ba118);

extern "C" bool fn_024577b8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
