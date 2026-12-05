#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100be254[];

extern "C" void* fn_0246ce54(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_100be254;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0246cec4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0246cf18(void*, void*) { return true; }

extern "C" void fn_0246d040(void*) {}

extern "C" bool fn_0246d4c4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_0246d508(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0246d54c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0246d558(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0246d564(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0246d570(void*) { return false; }

extern "C" bool fn_0246d578(void*) { return false; }

extern "C" bool fn_0246d580(void* p) { return true; }

extern "C" bool fn_0246d588(void* p) { return false; }

extern "C" bool fn_0246d590(void* p) { return false; }

extern "C" bool fn_0246d598(void*) { return true; }

extern "C" void fn_0246d5a0(void*) {}

extern "C" void* fn_0246d5a4(void*, void*) { return 0; }

extern "C" int fn_0246d5ac(const void*) { return 0; }

extern "C" bool fn_0246d5b4(void*, void*, void*) { return true; }

extern "C" void* fn_0246d5bc(const void*) { return 0; }

extern "C" bool fn_0246d5c4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0246d5d8(void*) {}

extern "C" void* fn_0246d5dc(const void*, unsigned int) { return 0; }

extern "C" bool fn_0246d904(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b050, data_1048b054, data_100be218, Token,
                            data_10485ed4, data_10486d3c, data_100be208, Token, data_10485ed0,
                            data_10486d38, data_100be1f8);

extern "C" bool fn_0246d90c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
