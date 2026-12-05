#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100954f4[];

extern "C" void* fn_023869b4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100954f4;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02386a18(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02386ac8(void*, void*) { return true; }

extern "C" bool fn_02386cfc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02386d08(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02386d14(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02386d20(void*) { return false; }

extern "C" bool fn_02386d28(void*) { return false; }

extern "C" void fn_02386d34(void*) {}

extern "C" bool fn_02386d38(void* p) { return false; }

extern "C" bool fn_02386d40(void* p) { return false; }

extern "C" bool fn_02386d48(void*) { return true; }

extern "C" void fn_02386d50(void*) {}

extern "C" void* fn_02386d54(void*, void*) { return 0; }

extern "C" int fn_02386d5c(const void*) { return 0; }

extern "C" bool fn_02386d64(void*, void*, void*) { return true; }

extern "C" void* fn_02386d6c(const void*) { return 0; }

extern "C" bool fn_02386d74(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02386d88(void*) {}

extern "C" void* fn_02386d8c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02386d98(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a2f8, data_1048a2fc, data_100954d0, Token,
                            data_10485ed4, data_10486d3c, data_100954c0, Token, data_10485ed0,
                            data_10486d38, data_100954b0);

extern "C" bool fn_02386da0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
