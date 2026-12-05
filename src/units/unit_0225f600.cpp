#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0225eecc(void*, const void*);

extern "C" unsigned char data_100652d4[];

extern "C" void* fn_0225f40c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(120);
        if (!storage)
            return storage;
    }
    fn_0225eecc(storage, arg);
    *(const void**)((char*)storage + 12) = data_100652d4;
    return storage;
}

extern "C" void fn_0225ef68(void* object, unsigned flags);

extern "C" void fn_0225f470(void* object, unsigned flags) {
    teardown::destroy<fn_0225ef68, 0, 0>(object, flags);
}

extern "C" bool fn_0225f654(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0225f660(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0225f66c(void*) { return false; }

extern "C" bool fn_0225f674(void*) { return false; }

extern "C" bool fn_0225f67c(void* p) { return true; }

extern "C" bool fn_0225f684(void* p) { return false; }

extern "C" bool fn_0225f68c(void* p) { return false; }

extern "C" bool fn_0225f694(void*) { return true; }

extern "C" void fn_0225f69c(void*) {}

extern "C" void* fn_0225f6a0(void*, void*) { return 0; }

extern "C" int fn_0225f6a8(const void*) { return 0; }

extern "C" bool fn_0225f6b0(void*, void*, void*) { return true; }

extern "C" void* fn_0225f6b8(const void*) { return 0; }

extern "C" bool fn_0225f6c0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0225f6d4(void*) {}

extern "C" void* fn_0225f6d8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0225f6e0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN8(Chain, Token, data_10489160, data_10489164, data_100652bc, Token,
                            data_10489158, data_1048915c, data_100652ac, Token, data_10489118,
                            data_1048911c, data_1006529c, Token, data_1048739c, data_104873a0,
                            data_1006528c, Token, data_10487388, data_10487384, data_1006527c,
                            Token, data_10487130, data_10487158, data_1006526c, Pointer,
                            data_10485ed4, data_10486d3c, data_1006525c, Token, data_10485ed0,
                            data_10486d38, data_1006524c);

extern "C" bool fn_0225f738(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
