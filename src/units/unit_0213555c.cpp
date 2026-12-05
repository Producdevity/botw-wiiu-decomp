#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02135394(int a0) {}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02135398(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10029968[];

extern "C" void* fn_021353ec(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10029968;
    return storage;
}

extern "C" void fn_02135450(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021354a4(void*, void*) { return true; }

extern "C" void fn_02135554(void*) {}

extern "C" bool fn_021355b0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021355bc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021355c8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021355d4(void*) { return false; }

extern "C" bool fn_021355dc(void*) { return false; }

extern "C" bool fn_021355e4(void* p) { return true; }

extern "C" bool fn_021355ec(void* p) { return false; }

extern "C" bool fn_021355f4(void* p) { return false; }

extern "C" bool fn_021355fc(void*) { return true; }

extern "C" void fn_02135604(void*) {}

extern "C" void* fn_02135608(void*, void*) { return 0; }

extern "C" int fn_02135610(const void*) { return 0; }

extern "C" bool fn_02135618(void*, void*, void*) { return true; }

extern "C" void* fn_02135620(const void*) { return 0; }

extern "C" bool fn_02135628(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0213563c(void*) {}

extern "C" void* fn_02135640(const void*, unsigned int) { return 0; }

extern "C" bool fn_02135648(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487b78, data_10487b7c, data_10029948, Token,
                            data_10485ed4, data_10486d3c, data_10029938, Token, data_10485ed0,
                            data_10486d38, data_10029928);

extern "C" bool fn_02135650(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
