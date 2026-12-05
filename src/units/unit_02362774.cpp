#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_022a09bc(void* object, unsigned flags);

extern "C" void fn_02362410(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_022a09bc, 0, 0>(object, release_flags);
}

extern "C" unsigned char data_1008f884[];

extern "C" unsigned char data_1008f86c[];

extern "C" unsigned char data_1008f878[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_022a0ad8(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" void fn_02362514(void* self) {
    SafeString key;
    if (true) {
        if (true) {
            fn_022a0ad8(self);
            key.vtable = &data_10263910;
            key.string = (const char*)data_1008f884;
            fn_030e9be0(self, (char*)self + 184, &key);
            key.vtable = &data_10263910;
            key.string = (const char*)data_1008f86c;
        }
        fn_030e9aa8(self, (char*)self + 188, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1008f884;
        key.string = (const char*)data_1008f878;
    }
    fn_030e9aa8(self, (char*)self + 196, &key);
}

extern "C" unsigned data_104bbc0c;

extern "C" float data_104bbc10;

extern "C" float data_104bbc14;

extern "C" unsigned data_104bbc18;

extern "C" const float data_1008f8a0;

extern "C" const float data_1008f8a4;

extern "C" void fn_02362774() {
    data_104bbc0c = 0;
    data_104bbc10 = data_1008f8a0;
    data_104bbc14 = data_1008f8a4;
    data_104bbc18 = 0x8004efu;
}

extern "C" bool fn_023627b4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023627c0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023627cc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023627d8(void* p) { return false; }

extern "C" bool fn_023627e0(void* p) { return false; }

extern "C" bool fn_023627e8(void* p) { return true; }

extern "C" bool fn_023627f0(void* p) { return false; }

extern "C" bool fn_023627f8(void* p) { return false; }

extern "C" bool fn_02362800(void* p) { return true; }

extern "C" void* fn_0236280c(void*, void*) { return 0; }

extern "C" int fn_02362814(const void*) { return 0; }

extern "C" bool fn_0236281c(void* p) { return true; }

extern "C" void* fn_02362824(const void*) { return 0; }

extern "C" bool fn_0236282c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02362840(void*) {}

extern "C" void* fn_02362844(const void*, unsigned int) { return 0; }

extern "C" bool fn_0236284c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048a110, data_1048a10c, data_1008f85c, Pointer,
                            data_104895e8, data_104895ec, data_1008f84c, Pointer, data_104895e0,
                            data_104895e4, data_1008f83c, Token, data_10485ed4, data_10486d3c,
                            data_1008f82c, Token, data_10485ed0, data_10486d38, data_1008f81c);

extern "C" bool fn_02362854(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
