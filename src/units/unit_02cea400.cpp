#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char fn_02ce99dc(void* p) { return *((unsigned char*)p + 16); }

extern "C" bool fn_02ce99e4(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101db3ac[];

extern "C" void* fn_02ce99ec(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101db3ac;
    return storage;
}

extern "C" bool fn_02cea628(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cea634(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cea640(void*) { return false; }

extern "C" bool fn_02cea648(void*) { return false; }

extern "C" bool fn_02cea650(void* p) { return true; }

extern "C" bool fn_02cea658(void*, void*) { return true; }

extern "C" bool fn_02cea664(void* p) { return false; }

extern "C" bool fn_02cea66c(void* p) { return false; }

extern "C" bool fn_02cea674(void*) { return true; }

extern "C" void fn_02cea67c(void*) {}

extern "C" void* fn_02cea680(void*, void*) { return 0; }

extern "C" int fn_02cea688(const void*) { return 0; }

extern "C" bool fn_02cea690(void*, void*, void*) { return true; }

extern "C" void* fn_02cea698(const void*) { return 0; }

extern "C" bool fn_02cea6a0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cea6b4(void*) {}

extern "C" void* fn_02cea6b8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cea6c0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10490088, data_1049112c, data_101db340, Pointer,
                            data_1048999c, data_104899a0, data_101db330, Pointer, data_10487130,
                            data_10487158, data_101db320, Token, data_10485ed4, data_10486d3c,
                            data_101db310, Token, data_10485ed0, data_10486d38, data_101db300);

extern "C" bool fn_02cea6c8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
