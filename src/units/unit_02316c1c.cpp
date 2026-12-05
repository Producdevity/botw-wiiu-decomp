#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10083924[];

extern "C" void* fn_02316a00(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10083924;
    *(unsigned char*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02316a6c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" void fn_02316ac0(void* p) { *((unsigned char*)p + 16) = 0; }

extern "C" bool fn_02316e44(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02316e50(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02316e5c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02316e68(void*) { return false; }

extern "C" bool fn_02316e70(void*) { return false; }

extern "C" bool fn_02316e78(void* p) { return true; }

extern "C" bool fn_02316e80(void*, void*) { return true; }

extern "C" void fn_02316e88(void*) {}

extern "C" bool fn_02316e90(void* p) { return false; }

extern "C" bool fn_02316e98(void* p) { return false; }

extern "C" bool fn_02316ea0(void*) { return true; }

extern "C" void fn_02316ea8(void*) {}

extern "C" void* fn_02316eac(void*, void*) { return 0; }

extern "C" int fn_02316eb4(const void*) { return 0; }

extern "C" bool fn_02316ebc(void*, void*, void*) { return true; }

extern "C" void* fn_02316ec4(const void*) { return 0; }

extern "C" bool fn_02316ecc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02316ee0(void*) {}

extern "C" void* fn_02316ee4(const void*, unsigned int) { return 0; }

extern "C" bool fn_02316eec(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489d18, data_10489d1c, data_100838ec, Token,
                            data_10485ed4, data_10486d3c, data_100838dc, Token, data_10485ed0,
                            data_10486d38, data_100838cc);

extern "C" bool fn_02316ef4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
