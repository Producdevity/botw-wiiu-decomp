#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1000eb94[];

extern "C" void* fn_0207fad0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1000eb94;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0207fb34(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0207fc40(void*, void*) { return true; }

extern "C" bool fn_0207fe98(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0207fea4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0207feb0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0207febc(void*) { return false; }

extern "C" bool fn_0207fec4(void*) { return false; }

extern "C" void fn_0207fed0(void*) {}

extern "C" bool fn_0207fed4(void* p) { return false; }

extern "C" bool fn_0207fedc(void* p) { return false; }

extern "C" bool fn_0207fee4(void*) { return true; }

extern "C" void fn_0207feec(void*) {}

extern "C" void* fn_0207fef0(void*, void*) { return 0; }

extern "C" int fn_0207fef8(const void*) { return 0; }

extern "C" bool fn_0207ff00(void*, void*, void*) { return true; }

extern "C" void* fn_0207ff08(const void*) { return 0; }

extern "C" bool fn_0207ff10(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0207ff24(void*) {}

extern "C" void* fn_0207ff28(const void*, unsigned int) { return 0; }

extern "C" bool fn_0207ff34(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048700c, data_10487010, data_1000eb30, Token,
                            data_10485ed4, data_10486d3c, data_1000eb20, Token, data_10485ed0,
                            data_10486d38, data_1000eb10);

extern "C" bool fn_0207ff3c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
