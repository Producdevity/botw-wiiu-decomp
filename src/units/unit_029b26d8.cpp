extern "C" bool fn_029b2554(void* p) { return false; }

extern "C" bool fn_029b255c(void* p) { return false; }

extern "C" bool fn_029b2568(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_101798dc[];

extern "C" void* fn_029b2574(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_030ff6a0(storage, arg);
    *(const void**)((char*)storage + 16) = data_101798dc;
    return storage;
}

extern "C" unsigned data_104f66a8;

extern "C" float data_104f66ac;

extern "C" float data_104f66b0;

extern "C" unsigned data_104f66b4;

extern "C" const float data_101798d4;

extern "C" const float data_101798d8;

extern "C" void fn_029b26d8() {
    data_104f66a8 = 0;
    data_104f66ac = data_101798d4;
    data_104f66b0 = data_101798d8;
    data_104f66b4 = 0x8004efu;
}
