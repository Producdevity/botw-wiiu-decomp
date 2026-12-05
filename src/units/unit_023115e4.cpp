#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10082a08[];

extern "C" void* fn_023112bc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10082a08;
    *(unsigned char*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0231132c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0231180c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02311818(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02311824(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02311830(void*) { return false; }

extern "C" bool fn_02311838(void*) { return false; }

extern "C" bool fn_02311840(void* p) { return true; }

extern "C" void fn_02311848(void*) {}

extern "C" bool fn_02311850(void* p) { return false; }

extern "C" bool fn_02311858(void* p) { return false; }

extern "C" bool fn_02311860(void*) { return true; }

extern "C" void fn_02311868(void*) {}

extern "C" void* fn_0231186c(void*, void*) { return 0; }

extern "C" int fn_02311874(const void*) { return 0; }

extern "C" bool fn_0231187c(void*, void*, void*) { return true; }

extern "C" void* fn_02311884(const void*) { return 0; }

extern "C" bool fn_0231188c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023118a0(void*) {}

extern "C" void* fn_023118a4(const void*, unsigned int) { return 0; }

extern "C" bool fn_023118ac(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489cd8, data_10489cdc, data_100829ac, Token,
                            data_10485ed4, data_10486d3c, data_1008299c, Token, data_10485ed0,
                            data_10486d38, data_1008298c);

extern "C" bool fn_023118b4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
