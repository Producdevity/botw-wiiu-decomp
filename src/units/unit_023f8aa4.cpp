#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100a913c[];

extern "C" void* fn_023f87d8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_100a913c;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023f8844(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023f8934(void*, void*) { return true; }

extern "C" bool fn_023f8cb8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_023f8cfc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023f8d08(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023f8d14(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023f8d20(void*) { return false; }

extern "C" bool fn_023f8d28(void*) { return false; }

extern "C" void fn_023f8d34(void*) {}

extern "C" bool fn_023f8d38(void* p) { return false; }

extern "C" bool fn_023f8d40(void* p) { return false; }

extern "C" bool fn_023f8d48(void*) { return true; }

extern "C" void fn_023f8d50(void*) {}

extern "C" void* fn_023f8d54(void*, void*) { return 0; }

extern "C" int fn_023f8d5c(const void*) { return 0; }

extern "C" bool fn_023f8d64(void*, void*, void*) { return true; }

extern "C" void* fn_023f8d6c(const void*) { return 0; }

extern "C" bool fn_023f8d74(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023f8d88(void*) {}

extern "C" void* fn_023f8d8c(const void*, unsigned int) { return 0; }

extern "C" bool fn_023f8f28(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a958, data_1048a95c, data_100a9104, Token,
                            data_10485ed4, data_10486d3c, data_100a90f4, Token, data_10485ed0,
                            data_10486d38, data_100a90e4);

extern "C" bool fn_023f8f30(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
