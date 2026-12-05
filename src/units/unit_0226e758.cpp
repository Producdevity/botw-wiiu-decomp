#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_1006835c;

extern "C" float data_10068318;

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0226e324(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(44);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = &data_1006835c;
    void* member = (char*)storage + 16;
    if (!member)
        member = fn_0308e578(20);
    if (member) {
        *(unsigned*)((char*)member + 0) = 0;
        *(unsigned*)((char*)member + 4) = 0;
        *(unsigned*)((char*)member + 8) = 0;
        *(unsigned*)((char*)member + 12) = 0;
        *(unsigned*)((char*)member + 16) = 0;
    }
    *(float*)((char*)storage + 36) = data_10068318;
    *(float*)((char*)storage + 40) = data_10068318;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0226e3c8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0226e41c(void* p) { return true; }

extern "C" unsigned data_104b16d0;

extern "C" float data_104b16d4;

extern "C" float data_104b16d8;

extern "C" unsigned data_104b16dc;

extern "C" const float data_10068354;

extern "C" const float data_10068358;

extern "C" void fn_0226e758() {
    data_104b16d0 = 0;
    data_104b16d4 = data_10068354;
    data_104b16d8 = data_10068358;
    data_104b16dc = 0x8004efu;
}

extern "C" bool fn_0226e798(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0226e7dc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0226e7e8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0226e7f4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0226e800(void* p) { return false; }

extern "C" bool fn_0226e808(void* p) { return false; }

extern "C" bool fn_0226e810(void* p) { return true; }

extern "C" bool fn_0226e818(void* p) { return false; }

extern "C" bool fn_0226e820(void* p) { return false; }

extern "C" bool fn_0226e828(void* p) { return true; }

extern "C" void* fn_0226e834(void*, void*) { return 0; }

extern "C" int fn_0226e83c(const void*) { return 0; }

extern "C" bool fn_0226e844(void* p) { return true; }

extern "C" void* fn_0226e84c(const void*) { return 0; }

extern "C" bool fn_0226e854(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0226e868(void*) {}

extern "C" void* fn_0226e86c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0226ea04(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048929c, data_104892a0, data_10068308, Token,
                            data_10485ed4, data_10486d3c, data_100682f8, Token, data_10485ed0,
                            data_10486d38, data_100682e8);

extern "C" bool fn_0226ea0c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
