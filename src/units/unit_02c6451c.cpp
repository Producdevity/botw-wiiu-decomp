#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c642b0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02c64304(void* p) { return *((unsigned char*)p + 16); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02aa9b78(void* object, void* argument);

extern "C" unsigned char data_101c8c58[];

extern "C" void* fn_02c6430c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02aa9b78(storage, (void*)a);
    *(const void**)((char*)storage + 12) = data_101c8c58;
    *(unsigned char*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" bool fn_02c64744(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c64750(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c6475c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02c64768(void* p) { return false; }

extern "C" bool fn_02c64770(void* p) { return false; }

extern "C" bool fn_02c64778(void* p) { return true; }

extern "C" bool fn_02c64780(void* p) { return true; }

extern "C" bool fn_02c6478c(void* p) { return false; }

extern "C" bool fn_02c64794(void* p) { return false; }

extern "C" bool fn_02c6479c(void* p) { return true; }

extern "C" void* fn_02c647a8(void*, void*) { return 0; }

extern "C" int fn_02c647b0(const void*) { return 0; }

extern "C" bool fn_02c647b8(void* p) { return true; }

extern "C" void* fn_02c647c0(const void*) { return 0; }

extern "C" bool fn_02c647c8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c647dc(void*) {}

extern "C" void* fn_02c647e0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c647e8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048999c, data_104899a0, data_101c8c34, Pointer,
                            data_10487130, data_10487158, data_101c8c24, Pointer, data_10485ed4,
                            data_10486d3c, data_101c8c14, Pointer, data_10485ed0, data_10486d38,
                            data_101c8c04);

extern "C" bool fn_02c647f0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
