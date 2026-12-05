#include "botw/safe_string.h"

extern "C" bool fn_029cb100(void* p) { return false; }

extern "C" bool fn_029cb108(void* p) { return false; }

extern "C" bool fn_029cb110(void* p) { return true; }

extern "C" unsigned char data_1017ec70[];

extern "C" unsigned char data_1017ec5c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_029caa70(void* self);

extern "C" void fn_030ff774(void*, void*, void*);

extern "C" void fn_030ff740(void*, void*, const SafeString*);

extern "C" void fn_029cbc88(void* self) {
    SafeString key;
    if (true) {
        fn_029caa70(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017ec70;
        fn_030ff774(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017ec5c;
    }
    fn_030ff740(self, (char*)self + 36, &key);
}

extern "C" unsigned data_104f8950;

extern "C" float data_104f8954;

extern "C" float data_104f8958;

extern "C" unsigned data_104f895c;

extern "C" const float data_1017ec80;

extern "C" const float data_1017ec84;

extern "C" void fn_029cc0fc() {
    data_104f8950 = 0;
    data_104f8954 = data_1017ec80;
    data_104f8958 = data_1017ec84;
    data_104f895c = 0x8004efu;
}
