#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_10085780[];

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0231eefc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10085780;
    void* member = (char*)storage + 16;
    if (!member)
        member = fn_0308e578(8);
    if (member) {
        int offset = 0;
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + offset) = data_10263a00;
    }
    *(unsigned char*)((char*)storage + 24) = 0;
    *(unsigned*)((char*)storage + 28) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0231ef9c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0231eff0(void* p) { return true; }

extern "C" bool fn_0231f6b0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0231f6bc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0231f6c8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0231f6d4(void* p) { return false; }

extern "C" bool fn_0231f6dc(void* p) { return false; }

extern "C" bool fn_0231f6e4(void* p) { return true; }

extern "C" bool fn_0231f6ec(void* p) { return false; }

extern "C" bool fn_0231f6f4(void* p) { return false; }

extern "C" bool fn_0231f6fc(void* p) { return true; }

extern "C" void* fn_0231f708(void*, void*) { return 0; }

extern "C" int fn_0231f710(const void*) { return 0; }

extern "C" bool fn_0231f718(void* p) { return true; }

extern "C" void* fn_0231f720(const void*) { return 0; }

extern "C" bool fn_0231f728(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0231f73c(void*) {}

extern "C" void* fn_0231f740(const void*, unsigned int) { return 0; }

extern "C" bool fn_0231f8f8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489de0, data_10489de4, data_10085720, Token,
                            data_10485ed4, data_10486d3c, data_10085710, Token, data_10485ed0,
                            data_10486d38, data_10085700);

extern "C" bool fn_0231f900(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
