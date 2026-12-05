#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_022a0df4(void* p) { return true; }

extern "C" unsigned char data_10070664[];

extern "C" unsigned char data_10070658[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0243800c(void*);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_022a0ee4(void* self) {
    SafeString key;
    if (true) {
        fn_0243800c(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10070664;
        fn_030e9d18(self, (char*)self + 96, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10070658;
    }
    fn_030e9aa8(self, (char*)self + 100, &key);
}

extern "C" bool fn_022a1004(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022a1010(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022a101c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022a1028(void* p) { return false; }

extern "C" bool fn_022a1030(void* p) { return false; }

extern "C" bool fn_022a1038(void* p) { return true; }

extern "C" bool fn_022a1040(void* p) { return false; }

extern "C" bool fn_022a1048(void* p) { return false; }

extern "C" bool fn_022a1050(void* p) { return true; }

extern "C" void* fn_022a105c(void*, void*) { return 0; }

extern "C" int fn_022a1064(const void*) { return 0; }

extern "C" bool fn_022a106c(void* p) { return true; }

extern "C" void* fn_022a1074(const void*) { return 0; }

extern "C" bool fn_022a107c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022a1090(void*) {}

extern "C" void* fn_022a1094(const void*, unsigned int) { return 0; }

extern "C" bool fn_022a109c(void*, const void*) { return true; }

extern "C" bool fn_022a1108(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104895f4, data_104895f0, data_10070644, Pointer,
                            data_10489210, data_1048920c, data_10070634, Pointer, data_10487130,
                            data_10487158, data_10070624, Token, data_10485ed4, data_10486d3c,
                            data_10070614, Token, data_10485ed0, data_10486d38, data_10070604);

extern "C" bool fn_022a1110(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
