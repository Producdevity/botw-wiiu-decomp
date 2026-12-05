#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" float data_1000e9b8;

extern "C" int data_1000ea10;

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0207eb98(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = &data_1000ea10;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    *(float*)((char*)storage + 24) = data_1000e9b8;
    *(unsigned*)((char*)storage + 28) = 0;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0207ec1c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0207ec70(void* p) { return true; }

extern "C" bool fn_0207f7a0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_0207f7e4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0207f7f0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0207f7fc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0207f808(void* p) { return false; }

extern "C" bool fn_0207f810(void* p) { return false; }

extern "C" bool fn_0207f818(void* p) { return true; }

extern "C" bool fn_0207f820(void* p) { return false; }

extern "C" bool fn_0207f828(void* p) { return false; }

extern "C" bool fn_0207f830(void* p) { return true; }

extern "C" void* fn_0207f83c(void*, void*) { return 0; }

extern "C" int fn_0207f844(const void*) { return 0; }

extern "C" bool fn_0207f84c(void* p) { return true; }

extern "C" void* fn_0207f854(const void*) { return 0; }

extern "C" bool fn_0207f85c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0207f870(void*) {}

extern "C" void* fn_0207f874(const void*, unsigned int) { return 0; }

extern "C" bool fn_0207fa0c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486ff0, data_10486ff4, data_1000e968, Token,
                            data_10485ed4, data_10486d3c, data_1000e958, Token, data_10485ed0,
                            data_10486d38, data_1000e948);

extern "C" bool fn_0207fa14(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
