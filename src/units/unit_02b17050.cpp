extern "C" void* fn_037966a8(void* context);

extern "C" void* fn_02b16ec8(void* context) {
    if (context)
        return fn_037966a8(context);
    return context;
}

extern "C" void* fn_02b16ec8(void* context);

extern "C" void* fn_02b16ef0(void* context);

extern "C" void* fn_02b16f58(void* context) { return fn_02b16ef0(fn_02b16ec8(context)); }

extern "C" bool fn_02b16f24(void* context);

extern "C" bool fn_02b16f7c(void* context) { return fn_02b16f24(fn_02b16ec8(context)); }

extern "C" int fn_0344a464(void*);

extern "C" bool fn_02b16fa0(void* context) {
    if (context) {
        bool result = fn_0344a464(context) == 3;
        return result;
    }
    return false;
}

extern "C" bool fn_02b16fa0(void* context);

extern "C" bool fn_02b1702c(void* context) { return fn_02b16fa0(fn_02b16ec8(context)); }

extern "C" unsigned data_10509ec4;

extern "C" float data_10509ec8;

extern "C" float data_10509ecc;

extern "C" unsigned data_10509ed0;

extern "C" const float data_101ab778;

extern "C" const float data_101ab77c;

extern "C" void fn_02b17050() {
    data_10509ec4 = 0;
    data_10509ec8 = data_101ab778;
    data_10509ecc = data_101ab77c;
    data_10509ed0 = 0x8004efu;
}
