#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029ad3f0(void* p) { return false; }

extern "C" bool fn_029ad3f8(void* p) { return false; }

extern "C" bool fn_029ad404(void* p) { return true; }

extern "C" void fn_029ad4b4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029ad4c8(void* p) { return true; }

extern "C" unsigned char data_101787d0[];

extern "C" unsigned char data_101787e4[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ff810(void*, void*, const SafeString*);

extern "C" void fn_030ff740(void*, void*, const SafeString*);

extern "C" void fn_029ad614(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101787d0;
        fn_030ff810(self, (char*)self + 20, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101787e4;
    }
    fn_030ff740(self, (char*)self + 24, &key);
}

extern "C" unsigned data_104f6260;

extern "C" float data_104f6264;

extern "C" float data_104f6268;

extern "C" unsigned data_104f626c;

extern "C" const float data_101787f8;

extern "C" const float data_101787fc;

extern "C" void fn_029ad688() {
    data_104f6260 = 0;
    data_104f6264 = data_101787f8;
    data_104f6268 = data_101787fc;
    data_104f626c = 0x8004efu;
}
