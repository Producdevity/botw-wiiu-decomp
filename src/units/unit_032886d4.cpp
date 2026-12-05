#include "botw/runtime_type_chain.h"

extern "C" bool fn_032884c8(void* p) { return false; }

extern "C" bool fn_032884d0(void* p) { return false; }

extern "C" bool fn_032884d8(void* p) { return false; }

extern "C" bool fn_032884e0(void* p) { return false; }

extern "C" bool fn_032884e8(void* p) { return false; }

extern "C" void* fn_032884f0(void* p) { return (char*)p + 12; }

extern "C" unsigned data_1054cb98;

extern "C" float data_1054cb9c;

extern "C" float data_1054cba0;

extern "C" unsigned data_1054cba4;

extern "C" const float data_102a1270;

extern "C" const float data_102a1274;

extern "C" void fn_032886d4() {
    data_1054cb98 = 0;
    data_1054cb9c = data_102a1270;
    data_1054cba0 = data_102a1274;
    data_1054cba4 = 0x8004efu;
}

extern "C" bool fn_032887c0(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487e70, data_1049298c, data_102a1260, Pointer,
                            data_10486e3c, data_10487328, data_102a1250, Pointer, data_10485cd8,
                            data_10485cdc, data_102a1240, Pointer, data_10485cd0, data_10485cd4,
                            data_102a1230);

extern "C" bool fn_032887fc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
