#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned fn_022a5fcc(void* p) { return *(unsigned*)((char*)p + 56); }

extern "C" unsigned fn_022a5fd4(void* p) { return *(unsigned*)((char*)p + 60); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_022a6794(void*, const void*);

extern "C" unsigned char data_10071620[];

extern "C" void* fn_022a5fdc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(76);
        if (!storage)
            return storage;
    }
    fn_022a6794(storage, arg);
    *(const void**)((char*)storage + 12) = data_10071620;
    return storage;
}

extern "C" void fn_022a686c(void* object, unsigned flags);

extern "C" void fn_022a6040(void* object, unsigned flags) {
    teardown::destroy<fn_022a686c, 0, 0>(object, flags);
}

extern "C" bool fn_022a6458(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022a6464(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022a6470(void*) { return false; }

extern "C" bool fn_022a6478(void*) { return false; }

extern "C" bool fn_022a6480(void* p) { return true; }

extern "C" bool fn_022a6488(void* p) { return false; }

extern "C" bool fn_022a6490(void* p) { return false; }

extern "C" bool fn_022a6498(void*) { return true; }

extern "C" void fn_022a64a0(void*) {}

extern "C" void* fn_022a64a4(void*, void*) { return 0; }

extern "C" int fn_022a64ac(const void*) { return 0; }

extern "C" bool fn_022a64b4(void*, void*, void*) { return true; }

extern "C" void* fn_022a64bc(const void*) { return 0; }

extern "C" bool fn_022a64c4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022a64d8(void*) {}

extern "C" void* fn_022a64dc(const void*, unsigned int) { return 0; }

extern "C" bool fn_022a64e4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN8(Chain, Token, data_10489654, data_10489650, data_100715ec, Token,
                            data_1048964c, data_10489648, data_100715dc, Token, data_104877bc,
                            data_104877c0, data_100715cc, Token, data_1048739c, data_104873a0,
                            data_100715bc, Token, data_10487388, data_10487384, data_100715ac,
                            Token, data_10487130, data_10487158, data_1007159c, Pointer,
                            data_10485ed4, data_10486d3c, data_1007158c, Token, data_10485ed0,
                            data_10486d38, data_1007157c);

extern "C" bool fn_022a653c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
