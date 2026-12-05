#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10082604[];

extern "C" void* fn_023103ec(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10082604;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02310450(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02310860(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0231086c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02310878(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02310884(void*) { return false; }

extern "C" bool fn_0231088c(void*) { return false; }

extern "C" bool fn_02310894(void*, void*) { return true; }

extern "C" void fn_023108a0(void*) {}

extern "C" bool fn_023108a8(void* p) { return false; }

extern "C" bool fn_023108b0(void* p) { return false; }

extern "C" bool fn_023108b8(void*) { return true; }

extern "C" void fn_023108c0(void*) {}

extern "C" void* fn_023108c4(void*, void*) { return 0; }

extern "C" int fn_023108cc(const void*) { return 0; }

extern "C" bool fn_023108d4(void*, void*, void*) { return true; }

extern "C" void* fn_023108dc(const void*) { return 0; }

extern "C" bool fn_023108e4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023108f8(void*) {}

extern "C" void* fn_023108fc(const void*, unsigned int) { return 0; }

extern "C" bool fn_02310908(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489cc0, data_10489cc4, data_100825b8, Token,
                            data_10485ed4, data_10486d3c, data_100825a8, Token, data_10485ed0,
                            data_10486d38, data_10082598);

extern "C" bool fn_02310910(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
