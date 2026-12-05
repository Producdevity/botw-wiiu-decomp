#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10095ce8[];

extern "C" void* fn_02388b24(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10095ce8;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02388b88(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02388bdc(void*, void*) { return true; }

extern "C" void fn_02388cec(void*) {}

extern "C" bool fn_02388f0c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02388f18(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02388f24(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02388f30(void*) { return false; }

extern "C" bool fn_02388f38(void*) { return false; }

extern "C" bool fn_02388f40(void* p) { return true; }

extern "C" bool fn_02388f48(void* p) { return false; }

extern "C" bool fn_02388f50(void* p) { return false; }

extern "C" bool fn_02388f58(void*) { return true; }

extern "C" void fn_02388f60(void*) {}

extern "C" void* fn_02388f64(void*, void*) { return 0; }

extern "C" int fn_02388f6c(const void*) { return 0; }

extern "C" bool fn_02388f74(void*, void*, void*) { return true; }

extern "C" void* fn_02388f7c(const void*) { return 0; }

extern "C" bool fn_02388f84(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02388f98(void*) {}

extern "C" void* fn_02388f9c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02388fa4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a330, data_1048a334, data_10095cc4, Token,
                            data_10485ed4, data_10486d3c, data_10095cb4, Token, data_10485ed0,
                            data_10486d38, data_10095ca4);

extern "C" bool fn_02388fac(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
