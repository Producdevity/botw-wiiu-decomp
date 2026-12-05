#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0231e7c4(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10085600[];

extern "C" void* fn_0231e7d4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10085600;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0231e844(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" int fn_0231e898(void* object, int value) {
    *(int*)((char*)object + 16) = value;
    return 1;
}

extern "C" bool fn_0231ed98(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0231eda4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0231edb0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0231edbc(void*) { return false; }

extern "C" bool fn_0231edc4(void*) { return false; }

extern "C" bool fn_0231edcc(void* p) { return true; }

extern "C" void fn_0231edd4(void*) {}

extern "C" bool fn_0231eddc(void* p) { return false; }

extern "C" bool fn_0231ede4(void* p) { return false; }

extern "C" bool fn_0231edec(void*) { return true; }

extern "C" void fn_0231edf4(void*) {}

extern "C" void* fn_0231edf8(void*, void*) { return 0; }

extern "C" int fn_0231ee00(const void*) { return 0; }

extern "C" bool fn_0231ee08(void*, void*, void*) { return true; }

extern "C" void* fn_0231ee10(const void*) { return 0; }

extern "C" bool fn_0231ee18(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0231ee2c(void*) {}

extern "C" void* fn_0231ee30(const void*, unsigned int) { return 0; }

extern "C" bool fn_0231ee38(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489dd8, data_10489ddc, data_10085548, Token,
                            data_10485ed4, data_10486d3c, data_10085538, Token, data_10485ed0,
                            data_10486d38, data_10085528);

extern "C" bool fn_0231ee40(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
