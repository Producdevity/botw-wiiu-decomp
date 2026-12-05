#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029b00b4(void* p) { return false; }

extern "C" bool fn_029b00bc(void* p) { return false; }

extern "C" bool fn_029b00c8(void* p) { return true; }

extern "C" void fn_029b0188(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029b019c(void* p) { return true; }

extern "C" unsigned char data_101791f4[];

extern "C" unsigned char data_10179200[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ff7a8(void*, void*, void*);

extern "C" void fn_029b02ac(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101791f4;
        fn_030ff7a8(self, (char*)self + 20, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10179200;
    }
    fn_030ff7a8(self, (char*)self + 24, &key);
}

extern "C" unsigned data_104f64b4;

extern "C" float data_104f64b8;

extern "C" float data_104f64bc;

extern "C" unsigned data_104f64c0;

extern "C" const float data_1017920c;

extern "C" const float data_10179210;

extern "C" void fn_029b0320() {
    data_104f64b4 = 0;
    data_104f64b8 = data_1017920c;
    data_104f64bc = data_10179210;
    data_104f64c0 = 0x8004efu;
}

extern "C" bool fn_029b0360(void* p) { return false; }

extern "C" bool fn_029b0368(void* p) { return false; }

extern "C" bool fn_029b0374(void* p) { return true; }
