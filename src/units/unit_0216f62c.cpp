#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_10034b88;

extern "C" float data_10034ad8;

extern "C" void* fn_0216e6e4(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0216f0ac(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(152);
        if (!storage)
            return storage;
    }
    fn_0216e6e4(storage, arg);
    *(const void**)((char*)storage + 12) = &data_10034b88;
    void* member = (char*)storage + 128;
    if (!member)
        member = fn_0308e578(20);
    if (member) {
        *(unsigned*)((char*)member + 0) = 0;
        *(unsigned*)((char*)member + 4) = 0;
        *(unsigned*)((char*)member + 8) = 0;
        *(unsigned*)((char*)member + 12) = 0;
        *(unsigned*)((char*)member + 16) = 0;
    }
    *(float*)((char*)storage + 148) = data_10034ad8;
    return storage;
}

extern "C" void fn_0216e754(void* object, unsigned flags);

extern "C" void fn_0216f14c(void* object, unsigned flags) {
    teardown::destroy<fn_0216e754, 0, 0>(object, flags);
}

extern "C" bool fn_0216f854(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0216f860(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0216f86c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0216f878(void* p) { return false; }

extern "C" bool fn_0216f880(void* p) { return false; }

extern "C" bool fn_0216f888(void* p) { return true; }

extern "C" bool fn_0216f890(void* p) { return false; }

extern "C" bool fn_0216f898(void* p) { return false; }

extern "C" bool fn_0216f8a0(void* p) { return true; }

extern "C" void* fn_0216f8ac(void*, void*) { return 0; }

extern "C" int fn_0216f8b4(const void*) { return 0; }

extern "C" bool fn_0216f8bc(void* p) { return true; }

extern "C" void* fn_0216f8c4(const void*) { return 0; }

extern "C" bool fn_0216f8cc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0216f8e0(void*) {}

extern "C" void* fn_0216f8e4(const void*, unsigned int) { return 0; }

extern "C" bool fn_0216f8ec(void*, const void*) { return true; }

extern "C" bool fn_0216f8f4(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10487fdc, data_10487fe0, data_10034a78, Pointer,
                            data_10487fd4, data_10487fd8, data_10034a68, Pointer, data_10487fcc,
                            data_10487fd0, data_10034a58, Token, data_10485ed4, data_10486d3c,
                            data_10034a48, Token, data_10485ed0, data_10486d38, data_10034a38);

extern "C" bool fn_0216f8fc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
