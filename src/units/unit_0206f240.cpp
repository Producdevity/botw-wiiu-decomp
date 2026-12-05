#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02067b38(void* object, unsigned flags);

extern "C" void fn_0206d63c(void* object, unsigned flags) {
    teardown::destroy<fn_02067b38, 0, 0>(object, flags);
}

extern "C" void fn_0383f67c(void*, void*);

extern "C" void fn_0206e8a0(char* object, void* other) { fn_0383f67c(object + 2012, other); }

extern "C" unsigned char data_1000b844[];

extern "C" unsigned char data_1000b858[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_020680ac(void*);

extern "C" void fn_030ea03c(void*, void*, void*);

extern "C" void fn_030ea0cc(void*, void*, void*);

extern "C" void fn_0206ee54(void* self) {
    SafeString key;
    if (true) {
        fn_020680ac(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1000b844;
        fn_030ea03c(self, (char*)self + 2004, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1000b858;
    }
    fn_030ea0cc(self, (char*)self + 2008, &key);
}

extern "C" bool fn_0206f4a4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0206f4b0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0206f4bc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0206f4c8(void*) { return false; }

extern "C" bool fn_0206f4d0(void*) { return false; }

extern "C" bool fn_0206f4d8(void*) { return true; }

extern "C" bool fn_0206f4e0(void*) { return false; }

extern "C" bool fn_0206f4e8(void*) { return false; }

extern "C" bool fn_0206f4f0(void*) { return true; }

extern "C" void* fn_0206f4fc(void*, void*) { return 0; }

extern "C" int fn_0206f504(const void*) { return 0; }

extern "C" bool fn_0206f50c(void*) { return true; }

extern "C" void* fn_0206f514(const void*) { return 0; }

extern "C" bool fn_0206f51c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0206f530(void*) {}

extern "C" void* fn_0206f534(const void*, unsigned int) { return 0; }

extern "C" bool fn_0206f53c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10486e08, data_10486e04, data_1000b6cc, Pointer,
                            data_10486d58, data_10486d54, data_1000b6bc, Pointer, data_10485ed4,
                            data_10486d3c, data_1000b6ac, Pointer, data_10485ed0, data_10486d38,
                            data_1000b69c);

extern "C" bool fn_0206f544(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
