#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100becd0[];

extern "C" void* fn_02473b70(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_100becd0;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02473bdc(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02473c30(void*, void*) { return true; }

extern "C" void fn_02473cd0(void*) {}

extern "C" unsigned data_104c9688;

extern "C" float data_104c968c;

extern "C" float data_104c9690;

extern "C" unsigned data_104c9694;

extern "C" const float data_100becc8;

extern "C" const float data_100beccc;

extern "C" void fn_02473e3c() {
    data_104c9688 = 0;
    data_104c968c = data_100becc8;
    data_104c9690 = data_100beccc;
    data_104c9694 = 0x8004efu;
}

extern "C" bool fn_02473e7c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02473ec0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02473ecc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02473ed8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02473ee4(void*) { return false; }

extern "C" bool fn_02473eec(void*) { return false; }

extern "C" bool fn_02473ef4(void* p) { return true; }

extern "C" bool fn_02473efc(void* p) { return false; }

extern "C" bool fn_02473f04(void* p) { return false; }

extern "C" bool fn_02473f0c(void*) { return true; }

extern "C" void fn_02473f14(void*) {}

extern "C" void* fn_02473f18(void*, void*) { return 0; }

extern "C" int fn_02473f20(const void*) { return 0; }

extern "C" bool fn_02473f28(void*, void*, void*) { return true; }

extern "C" void* fn_02473f30(const void*) { return 0; }

extern "C" bool fn_02473f38(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02473f4c(void*) {}

extern "C" void* fn_02473f50(const void*, unsigned int) { return 0; }

extern "C" bool fn_024740e8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b098, data_1048b09c, data_100becb0, Token,
                            data_10485ed4, data_10486d3c, data_100beca0, Token, data_10485ed0,
                            data_10486d38, data_100bec90);

extern "C" bool fn_024740f0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
