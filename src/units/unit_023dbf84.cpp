#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_023dbe90(void* p) { return true; }

extern "C" int fn_023dbea4(void* p) { return 66; }

extern "C" unsigned fn_023dbeac(void* p) { return *(unsigned*)(*(char**)((char*)p + 16) + 0); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_023bd970(void*, const void*);

extern "C" unsigned char data_100a4b94[];

extern "C" void* fn_023dbeb8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(240);
        if (!storage)
            return storage;
    }
    fn_023bd970(storage, arg);
    *(const void**)((char*)storage + 12) = data_100a4b94;
    return storage;
}

extern "C" void fn_023bda00(void* object, unsigned flags);

extern "C" void fn_023dbf1c(void* object, unsigned flags) {
    teardown::destroy<fn_023bda00, 0, 0>(object, flags);
}

extern "C" bool fn_023dc1ac(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023dc1b8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023dc1c4(void*) { return false; }

extern "C" bool fn_023dc1cc(void*) { return false; }

extern "C" bool fn_023dc1d4(void* p) { return true; }

extern "C" bool fn_023dc1dc(void* p) { return false; }

extern "C" bool fn_023dc1e4(void* p) { return false; }

extern "C" bool fn_023dc1ec(void*) { return true; }

extern "C" void fn_023dc1f4(void*) {}

extern "C" void* fn_023dc1f8(void*, void*) { return 0; }

extern "C" int fn_023dc200(const void*) { return 0; }

extern "C" bool fn_023dc208(void*, void*, void*) { return true; }

extern "C" void* fn_023dc210(const void*) { return 0; }

extern "C" bool fn_023dc218(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023dc22c(void*) {}

extern "C" void* fn_023dc230(const void*, unsigned int) { return 0; }

extern "C" bool fn_023dc238(void*, const void*) { return true; }

extern "C" bool fn_023dc240(void* p) { return *(int*)((char*)p + 140) == 1; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_023dc254, Token, data_1048a7d0, data_1048a7d4,
                            data_100a4b70, Token, data_1048a6b4, data_1048a6b8, data_100a4b60,
                            Pointer, data_104898bc, data_104898c0, data_100a4b50, Token,
                            data_1048710c, data_10487110, data_100a4b40, Token, data_10487104,
                            data_10487108, data_100a4b30, Pointer, data_10485ed4, data_10486d3c,
                            data_100a4b20, Token, data_10485ed0, data_10486d38, data_100a4b10);

extern "C" bool fn_023dc254(const void*, const RuntimeTag* other) {
    return RuntimeType_023dc254::isDerivedFrom(other);
}
