extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_1017929c[];

extern "C" void* fn_029b03f8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_030ff6a0(storage, arg);
    *(const void**)((char*)storage + 16) = data_1017929c;
    return storage;
}

extern "C" unsigned data_104f64c4;

extern "C" float data_104f64c8;

extern "C" float data_104f64cc;

extern "C" unsigned data_104f64d0;

extern "C" const float data_10179294;

extern "C" const float data_10179298;

extern "C" void fn_029b04a0() {
    data_104f64c4 = 0;
    data_104f64c8 = data_10179294;
    data_104f64cc = data_10179298;
    data_104f64d0 = 0x8004efu;
}
