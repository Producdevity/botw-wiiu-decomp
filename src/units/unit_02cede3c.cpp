#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cedd00(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02cedd54(void* p) { return true; }

extern "C" void fn_02cedd5c(void*) {}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101dbcf4[];

extern "C" void* fn_02cedd60(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101dbcf4;
    return storage;
}

extern "C" void fn_02ceddc4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02cede30(void*, void*) { return true; }

extern "C" bool fn_02cee064(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cee070(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cee07c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02cee088(void*) { return false; }

extern "C" bool fn_02cee090(void*) { return false; }

extern "C" bool fn_02cee098(void* p) { return false; }

extern "C" bool fn_02cee0a0(void* p) { return false; }

extern "C" bool fn_02cee0a8(void*) { return true; }

extern "C" void fn_02cee0b0(void*) {}

extern "C" void* fn_02cee0b4(void*, void*) { return 0; }

extern "C" int fn_02cee0bc(const void*) { return 0; }

extern "C" bool fn_02cee0c4(void*, void*, void*) { return true; }

extern "C" void* fn_02cee0cc(const void*) { return 0; }

extern "C" bool fn_02cee0d4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cee0e8(void*) {}

extern "C" void* fn_02cee0ec(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cee0f4(void*, const void*) { return true; }

extern "C" void fn_02cee100(void*) {}

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10490098, data_1049113c, data_101dbcd0, Pointer,
                            data_1048999c, data_104899a0, data_101dbcc0, Pointer, data_10487130,
                            data_10487158, data_101dbcb0, Token, data_10485ed4, data_10486d3c,
                            data_101dbca0, Token, data_10485ed0, data_10486d38, data_101dbc90);

extern "C" bool fn_02cee104(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
