#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100333a4[];

extern "C" void* fn_02165374(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_100333a4;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021653e0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02165434(void*, void*) { return true; }

extern "C" void fn_02165484(void*) {}

extern "C" bool fn_02165804(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02165848(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02165854(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02165860(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0216586c(void*) { return false; }

extern "C" bool fn_02165874(void*) { return false; }

extern "C" bool fn_0216587c(void* p) { return true; }

extern "C" bool fn_02165884(void* p) { return false; }

extern "C" bool fn_0216588c(void* p) { return false; }

extern "C" bool fn_02165894(void*) { return true; }

extern "C" void fn_0216589c(void*) {}

extern "C" void* fn_021658a0(void*, void*) { return 0; }

extern "C" int fn_021658a8(const void*) { return 0; }

extern "C" bool fn_021658b0(void*, void*, void*) { return true; }

extern "C" void* fn_021658b8(const void*) { return 0; }

extern "C" bool fn_021658c0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021658d4(void*) {}

extern "C" void* fn_021658d8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02165a70(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487f64, data_10487f68, data_10033370, Token,
                            data_10485ed4, data_10486d3c, data_10033360, Token, data_10485ed0,
                            data_10486d38, data_10033350);

extern "C" bool fn_02165a78(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
