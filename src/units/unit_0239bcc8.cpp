#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0239b2d4(void*, const void*);

extern "C" unsigned char data_1009919c[];

extern "C" void* fn_0239ba14(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(112);
        if (!storage)
            return storage;
    }
    fn_0239b2d4(storage, arg);
    *(const void**)((char*)storage + 12) = data_1009919c;
    return storage;
}

extern "C" void fn_0239b494(void* object, unsigned flags);

extern "C" void fn_0239ba78(void* object, unsigned flags) {
    teardown::destroy<fn_0239b494, 0, 0>(object, flags);
}

extern "C" bool fn_0239bef0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0239befc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0239bf08(void*) { return false; }

extern "C" bool fn_0239bf10(void*) { return false; }

extern "C" bool fn_0239bf18(void* p) { return true; }

extern "C" bool fn_0239bf20(void* p) { return false; }

extern "C" bool fn_0239bf28(void* p) { return false; }

extern "C" bool fn_0239bf30(void*) { return true; }

extern "C" void fn_0239bf38(void*) {}

extern "C" void* fn_0239bf3c(void*, void*) { return 0; }

extern "C" int fn_0239bf44(const void*) { return 0; }

extern "C" bool fn_0239bf4c(void*, void*, void*) { return true; }

extern "C" void* fn_0239bf54(const void*) { return 0; }

extern "C" bool fn_0239bf5c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0239bf70(void*) {}

extern "C" void* fn_0239bf74(const void*, unsigned int) { return 0; }

extern "C" bool fn_0239bf7c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN8(Chain, Token, data_1048a444, data_1048a448, data_10099178, Token,
                            data_1048a43c, data_1048a440, data_10099168, Token, data_104877bc,
                            data_104877c0, data_10099148, Token, data_1048739c, data_104873a0,
                            data_10099138, Token, data_10487388, data_10487384, data_10099128,
                            Token, data_10487130, data_10487158, data_10099118, Pointer,
                            data_10485ed4, data_10486d3c, data_10099108, Token, data_10485ed0,
                            data_10486d38, data_100990f8);

extern "C" bool fn_0239bfd4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
