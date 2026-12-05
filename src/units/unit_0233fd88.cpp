#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_022a1e18(void*, const void*);

extern "C" unsigned char data_1008935c[];

extern "C" void* fn_0233fab0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(76);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_022a1e18(storage, a);
    *(const void**)((char*)storage + 12) = data_1008935c;
    *(unsigned*)((char*)storage + 68) = 0;
    *(unsigned char*)((char*)storage + 72) = 0;
    return storage;
}

extern "C" void fn_022a1e88(void* object, unsigned flags);

extern "C" void fn_0233fb20(void* object, unsigned flags) {
    teardown::destroy<fn_022a1e88, 0, 0>(object, flags);
}

extern "C" unsigned data_104b9ae0;

extern "C" float data_104b9ae4;

extern "C" float data_104b9ae8;

extern "C" unsigned data_104b9aec;

extern "C" const float data_10089354;

extern "C" const float data_10089358;

extern "C" void fn_0233fd88() {
    data_104b9ae0 = 0;
    data_104b9ae4 = data_10089354;
    data_104b9ae8 = data_10089358;
    data_104b9aec = 0x8004efu;
}

extern "C" bool fn_0233fdc8(void* p) { return (*(unsigned char*)((char*)p + 11) >> 2) & 1; }

extern "C" bool fn_0233fdd4(void*) { return false; }

extern "C" bool fn_0233fddc(void*) { return false; }

extern "C" bool fn_0233fde4(void* p) { return true; }

extern "C" bool fn_0233fdec(void* p) { return false; }

extern "C" bool fn_0233fdf4(void* p) { return false; }

extern "C" bool fn_0233fdfc(void*) { return true; }

extern "C" void fn_0233fe04(void*) {}

extern "C" void* fn_0233fe08(void*, void*) { return 0; }

extern "C" int fn_0233fe10(const void*) { return 0; }

extern "C" bool fn_0233fe18(void*, void*, void*) { return true; }

extern "C" void* fn_0233fe20(const void*) { return 0; }

extern "C" bool fn_0233fe28(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0233fe3c(void*) {}

extern "C" void* fn_0233fe40(const void*, unsigned int) { return 0; }

extern "C" bool fn_0233fe48(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN8(Chain, Token, data_10489f14, data_10489f18, data_10089328, Token,
                            data_10489610, data_10489614, data_10089308, Token, data_104877bc,
                            data_104877c0, data_100892f8, Token, data_1048739c, data_104873a0,
                            data_100892e8, Token, data_10487388, data_10487384, data_100892d8,
                            Token, data_10487130, data_10487158, data_100892c8, Pointer,
                            data_10485ed4, data_10486d3c, data_100892b8, Token, data_10485ed0,
                            data_10486d38, data_100892a8);

extern "C" bool fn_0233feec(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
