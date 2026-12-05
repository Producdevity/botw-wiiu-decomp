#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10071aac[];

extern "C" void* fn_022a7840(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10071aac;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022a78ac(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_022a79a8(void*, void*) { return true; }

extern "C" bool fn_022a7b6c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_022a7bb0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022a7bbc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022a7bc8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022a7bd4(void*) { return false; }

extern "C" bool fn_022a7bdc(void*) { return false; }

extern "C" void fn_022a7be8(void*) {}

extern "C" bool fn_022a7bec(void* p) { return false; }

extern "C" bool fn_022a7bf4(void* p) { return false; }

extern "C" bool fn_022a7bfc(void*) { return true; }

extern "C" void fn_022a7c04(void*) {}

extern "C" void* fn_022a7c08(void*, void*) { return 0; }

extern "C" int fn_022a7c10(const void*) { return 0; }

extern "C" bool fn_022a7c18(void*, void*, void*) { return true; }

extern "C" void* fn_022a7c20(const void*) { return 0; }

extern "C" bool fn_022a7c28(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022a7c3c(void*) {}

extern "C" void* fn_022a7c40(const void*, unsigned int) { return 0; }

extern "C" bool fn_022a7ddc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489668, data_1048966c, data_10071a84, Token,
                            data_10485ed4, data_10486d3c, data_10071a74, Token, data_10485ed0,
                            data_10486d38, data_10071a64);

extern "C" bool fn_022a7de4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
