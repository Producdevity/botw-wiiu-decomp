#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_10029e20;

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02136314(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(48);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = &data_10029e20;
    *(unsigned char*)((char*)storage + 16) = 1;
    void* member = (char*)storage + 20;
    if (!member) {
        member = fn_0308e578(28);
        if (!member)
            return storage;
    }
    {
        *(unsigned*)((char*)member + 0) = 0;
        *(unsigned*)((char*)member + 4) = 0;
        *(unsigned*)((char*)member + 8) = 0;
        *(unsigned*)((char*)member + 12) = 0;
        *(unsigned*)((char*)member + 16) = 0;
        *(unsigned*)((char*)member + 20) = 0;
        *(unsigned*)((char*)member + 24) = 0;
    }
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021363b8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0213640c(void* p) { return true; }

extern "C" bool fn_02136a04(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02136a10(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02136a1c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02136a28(void* p) { return false; }

extern "C" bool fn_02136a30(void* p) { return false; }

extern "C" bool fn_02136a38(void* p) { return true; }

extern "C" bool fn_02136a40(void* p) { return false; }

extern "C" bool fn_02136a48(void* p) { return false; }

extern "C" bool fn_02136a50(void* p) { return true; }

extern "C" void* fn_02136a5c(void*, void*) { return 0; }

extern "C" int fn_02136a64(const void*) { return 0; }

extern "C" bool fn_02136a6c(void* p) { return true; }

extern "C" void* fn_02136a74(const void*) { return 0; }

extern "C" bool fn_02136a7c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02136a90(void*) {}

extern "C" void* fn_02136a94(const void*, unsigned int) { return 0; }

extern "C" bool fn_02136a9c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487b98, data_10487b9c, data_10029d48, Token,
                            data_10485ed4, data_10486d3c, data_10029d38, Token, data_10485ed0,
                            data_10486d38, data_10029d28);

extern "C" bool fn_02136aa4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
