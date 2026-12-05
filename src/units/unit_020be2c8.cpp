#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020bdf80(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_020be4b8(void*, const void*);

extern "C" unsigned char data_100162f8[];

extern "C" void* fn_020bdfd4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_020be4b8(storage, arg);
    *(const void**)((char*)storage + 12) = data_100162f8;
    return storage;
}

extern "C" bool fn_020be31c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020be328(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020be334(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020be340(void*) { return false; }

extern "C" bool fn_020be348(void*) { return false; }

extern "C" bool fn_020be350(void* p) { return true; }

extern "C" bool fn_020be358(void* p) { return false; }

extern "C" bool fn_020be360(void* p) { return false; }

extern "C" bool fn_020be368(void*) { return true; }

extern "C" void fn_020be370(void*) {}

extern "C" void* fn_020be374(void*, void*) { return 0; }

extern "C" int fn_020be37c(const void*) { return 0; }

extern "C" bool fn_020be384(void*, void*, void*) { return true; }

extern "C" void* fn_020be38c(const void*) { return 0; }

extern "C" bool fn_020be394(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020be3a8(void*) {}

extern "C" void* fn_020be3ac(const void*, unsigned int) { return 0; }

extern "C" bool fn_020be3b4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048733c, data_10487340, data_100162d0, Pointer,
                            data_10487334, data_10487338, data_100162c0, Pointer, data_10485ed4,
                            data_10486d3c, data_100162b0, Pointer, data_10485ed0, data_10486d38,
                            data_100162a0);

extern "C" bool fn_020be3bc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
