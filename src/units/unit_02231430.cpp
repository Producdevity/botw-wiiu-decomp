#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0222f1a4(void* object, unsigned flags);

extern "C" void fn_02230a54(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0222f1a4, 0, 0>(object, release_flags);
}

extern "C" unsigned char data_1005ce40[];

extern "C" unsigned char data_1005ce2c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0222f33c(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02230af4(void* self) {
    SafeString key;
    if (true) {
        fn_0222f33c(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1005ce40;
        fn_030e9be0(self, (char*)self + 140, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1005ce2c;
    }
    fn_030e9be0(self, (char*)self + 144, &key);
}

extern "C" bool fn_02231484(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02231490(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0223149c(void* p) { return false; }

extern "C" bool fn_022314a4(void* p) { return false; }

extern "C" bool fn_022314ac(void* p) { return true; }

extern "C" bool fn_022314b4(void* p) { return false; }

extern "C" bool fn_022314bc(void* p) { return false; }

extern "C" bool fn_022314c4(void* p) { return true; }

extern "C" void* fn_022314d0(void*, void*) { return 0; }

extern "C" int fn_022314d8(const void*) { return 0; }

extern "C" bool fn_022314e0(void* p) { return true; }

extern "C" void* fn_022314e8(const void*) { return 0; }

extern "C" bool fn_022314f0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02231504(void*) {}

extern "C" void* fn_02231508(const void*, unsigned int) { return 0; }

extern "C" bool fn_02231510(void*, const void*) { return true; }

extern "C" unsigned char fn_02231518(void* p) {
    return *(unsigned char*)(*(char**)((char*)p + 92) + 0);
}

extern "C" bool fn_02231524(void* p) { return false; }

extern "C" float fn_0223152c(void* p) { return *(float*)(*(char**)((char*)p + 80) + 0); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10488ed0, data_10488ecc, data_1005ce1c, Pointer,
                            data_104882a8, data_104882a4, data_1005ce0c, Pointer, data_104882a0,
                            data_1048829c, data_1005cdfc, Token, data_10485ed4, data_10486d3c,
                            data_1005cdec, Token, data_10485ed0, data_10486d38, data_1005cddc);

extern "C" bool fn_02231538(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
