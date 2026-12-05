typedef int s32;

extern "C" int fn_02e57cac(void);

extern "C" int fn_02e57ce0(void*);

extern "C" int fn_0378dce8(int, void*, void*);

extern "C" void fn_02e65ce8(s32 handle) {
    s32 context;

    if (handle != 0) {
        context = fn_02e57cac();
        if (context != 0) {
            fn_0378dce8(handle, (void*)(fn_02e57ce0((void*)context)), 0);
        }
    }
}

typedef unsigned char u8;

extern "C" bool fn_02c10bc4(void*, unsigned);

extern "C" int data_10467e08;

extern "C" u8 fn_02e65e64(void) {
    s32 resolvedAddress;

    if (((s32)data_10467e08 == 0) ||
        (resolvedAddress = fn_02e57ce0((void*)data_10467e08), ((resolvedAddress == 0) != 0))) {
        return 0U;
    }
    return fn_02c10bc4((void*)(resolvedAddress + 0x550), 1U);
}

extern "C" unsigned data_1052a244;

extern "C" float data_1052a248;

extern "C" float data_1052a24c;

extern "C" unsigned data_1052a250;

extern "C" const float data_102166f8;

extern "C" const float data_102166fc;

extern "C" void fn_02e66008() {
    data_1052a244 = 0;
    data_1052a248 = data_102166f8;
    data_1052a24c = data_102166fc;
    data_1052a250 = 0x8004efu;
}
