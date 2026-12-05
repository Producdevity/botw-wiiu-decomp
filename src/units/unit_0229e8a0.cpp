#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1006fc08[];

extern "C" void* fn_0229e600(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1006fc08;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0229e664(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0229e6b8(void*, void*) { return true; }

extern "C" void fn_0229e898(void*) {}

extern "C" bool fn_0229e8f4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0229e900(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0229e90c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0229e918(void*) { return false; }

extern "C" bool fn_0229e920(void*) { return false; }

extern "C" bool fn_0229e928(void* p) { return true; }

extern "C" bool fn_0229e930(void* p) { return false; }

extern "C" bool fn_0229e938(void* p) { return false; }

extern "C" bool fn_0229e940(void*) { return true; }

extern "C" void fn_0229e948(void*) {}

extern "C" void* fn_0229e94c(void*, void*) { return 0; }

extern "C" int fn_0229e954(const void*) { return 0; }

extern "C" bool fn_0229e95c(void*, void*, void*) { return true; }

extern "C" void* fn_0229e964(const void*) { return 0; }

extern "C" bool fn_0229e96c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0229e980(void*) {}

extern "C" void* fn_0229e984(const void*, unsigned int) { return 0; }

extern "C" bool fn_0229e98c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104895b0, data_104895b4, data_1006fbb8, Token,
                            data_10485ed4, data_10486d3c, data_1006fba8, Token, data_10485ed0,
                            data_10486d38, data_1006fb98);

extern "C" bool fn_0229e994(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
