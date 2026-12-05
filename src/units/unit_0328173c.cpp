#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030e9fac(void*, void*, void*);

extern "C" unsigned char data_1029f608[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_032816fc(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1029f608;
    }
    fn_030e9fac(self, (char*)self + 28, &key);
}

extern "C" unsigned data_1054cb10;

extern "C" float data_1054cb14;

extern "C" float data_1054cb18;

extern "C" unsigned data_1054cb1c;

extern "C" const float data_1029f614;

extern "C" const float data_1029f618;

extern "C" void fn_0328173c() {
    data_1054cb10 = 0;
    data_1054cb14 = data_1029f614;
    data_1054cb18 = data_1029f618;
    data_1054cb1c = 0x8004efu;
}

extern "C" void* fn_0328177c(void* p) { return (char*)p + 36; }

extern "C" bool fn_03281784(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_03281790(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0328179c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032817a8(void* p) { return false; }

extern "C" bool fn_032817b0(void* p) { return false; }

extern "C" bool fn_032817b8(void* p) { return true; }

extern "C" bool fn_032817c4(void* p) { return false; }

extern "C" bool fn_032817cc(void* p) { return true; }

extern "C" void* fn_032817d8(void*, void*) { return 0; }

extern "C" int fn_032817e0(const void*) { return 0; }

extern "C" bool fn_032817e8(void* p) { return true; }

extern "C" void* fn_032817f0(const void*) { return 0; }

extern "C" bool fn_032817f8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0328180c(void*) {}

extern "C" void* fn_03281810(const void*, unsigned int) { return 0; }

extern "C" bool fn_03281818(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048fe3c, data_10492984, data_1029f5e8, Pointer,
                            data_10486d78, data_10486e2c, data_1029f5d8, Pointer, data_10485ed4,
                            data_10486d3c, data_1029f5c8, Pointer, data_10485ed0, data_10486d38,
                            data_1029f5b8);

extern "C" bool fn_03281828(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
