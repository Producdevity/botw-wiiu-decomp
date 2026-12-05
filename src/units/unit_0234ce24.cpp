#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1008c134[];

extern "C" void* fn_0234cbd0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1008c134;
    *(unsigned char*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0234cc3c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0234cc90(void*, void*) { return true; }

extern "C" void fn_0234cc98(void* p) { *((unsigned char*)p + 16) = 0; }

extern "C" void fn_0234ce1c(void*) {}

extern "C" bool fn_0234d038(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0234d044(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0234d050(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0234d05c(void*) { return false; }

extern "C" bool fn_0234d064(void*) { return false; }

extern "C" bool fn_0234d06c(void* p) { return true; }

extern "C" bool fn_0234d074(void* p) { return false; }

extern "C" bool fn_0234d07c(void* p) { return false; }

extern "C" bool fn_0234d084(void*) { return true; }

extern "C" void fn_0234d08c(void*) {}

extern "C" void* fn_0234d090(void*, void*) { return 0; }

extern "C" int fn_0234d098(const void*) { return 0; }

extern "C" bool fn_0234d0a0(void*, void*, void*) { return true; }

extern "C" void* fn_0234d0a8(const void*) { return 0; }

extern "C" bool fn_0234d0b0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0234d0c4(void*) {}

extern "C" void* fn_0234d0c8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0234d0d0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489ff4, data_10489ff8, data_1008c110, Token,
                            data_10485ed4, data_10486d3c, data_1008c100, Token, data_10485ed0,
                            data_10486d38, data_1008c0f0);

extern "C" bool fn_0234d0d8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
