#include "botw/runtime_type_chain.h"

extern "C" bool fn_03281fa0(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487320, data_10487324, data_1029f7e8, Pointer,
                            data_10486e3c, data_10487328, data_1029f7d8, Pointer, data_10485cd8,
                            data_10485cdc, data_1029f7c8, Pointer, data_10485cd0, data_10485cd4,
                            data_1029f7b8);

extern "C" bool fn_03281fdc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" bool fn_032820e8(void* p) { return false; }

extern "C" const float data_1029f808;

extern "C" float fn_0328212c(void* p) { return data_1029f808; }

extern "C" bool fn_03282138(void* p) { return false; }

extern "C" bool fn_03282140(void* p) { return false; }

extern "C" bool fn_03282150(void* p) { return false; }

extern "C" bool fn_03282158(void* p) { return false; }

extern "C" unsigned data_1054cb30;

extern "C" float data_1054cb34;

extern "C" float data_1054cb38;

extern "C" unsigned data_1054cb3c;

extern "C" const float data_1029fd68;

extern "C" const float data_1029fd6c;

extern "C" void fn_03282830() {
    data_1054cb30 = 0;
    data_1054cb34 = data_1029fd68;
    data_1054cb38 = data_1029fd6c;
    data_1054cb3c = 0x8004efu;
}
