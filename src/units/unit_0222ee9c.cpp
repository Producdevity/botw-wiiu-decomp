#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0222f1a4(void* object, unsigned flags);

extern "C" void fn_0222e698(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0222f1a4, 0, 0>(object, release_flags);
}

extern "C" unsigned char data_1005c800[];

extern "C" unsigned char data_1005c818[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0222f33c(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_0222eaf8(void* self) {
    SafeString key;
    if (true) {
        fn_0222f33c(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1005c800;
        fn_030e9be0(self, (char*)self + 140, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1005c818;
    }
    fn_030e9be0(self, (char*)self + 144, &key);
}

extern "C" bool fn_0222eefc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0222ef08(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0222ef14(void* p) { return false; }

extern "C" bool fn_0222ef1c(void* p) { return false; }

extern "C" bool fn_0222ef24(void* p) { return true; }

extern "C" bool fn_0222ef2c(void* p) { return false; }

extern "C" bool fn_0222ef34(void* p) { return false; }

extern "C" bool fn_0222ef3c(void* p) { return true; }

extern "C" void* fn_0222ef48(void*, void*) { return 0; }

extern "C" int fn_0222ef50(const void*) { return 0; }

extern "C" bool fn_0222ef58(void* p) { return true; }

extern "C" void* fn_0222ef60(const void*) { return 0; }

extern "C" bool fn_0222ef68(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0222ef7c(void*) {}

extern "C" void* fn_0222ef80(const void*, unsigned int) { return 0; }

extern "C" bool fn_0222ef88(void*, const void*) { return true; }

extern "C" unsigned char fn_0222ef90(void* p) {
    return *(unsigned char*)(*(char**)((char*)p + 92) + 0);
}

extern "C" bool fn_0222ef9c(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10488ec8, data_10488ec4, data_1005c7c8, Pointer,
                            data_104882a8, data_104882a4, data_1005c7b8, Pointer, data_104882a0,
                            data_1048829c, data_1005c7a8, Token, data_10485ed4, data_10486d3c,
                            data_1005c798, Token, data_10485ed0, data_10486d38, data_1005c788);

extern "C" bool fn_0222efa4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
