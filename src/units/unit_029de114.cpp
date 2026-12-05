extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_101830f8[];

extern "C" void* fn_029de024(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_030ff6a0(storage, arg);
    *(const void**)((char*)storage + 16) = data_101830f8;
    return storage;
}

extern "C" unsigned data_104fa9cc;

extern "C" float data_104fa9d0;

extern "C" float data_104fa9d4;

extern "C" unsigned data_104fa9d8;

extern "C" const float data_101830f0;

extern "C" const float data_101830f4;

extern "C" void fn_029de114() {
    data_104fa9cc = 0;
    data_104fa9d0 = data_101830f0;
    data_104fa9d4 = data_101830f4;
    data_104fa9d8 = 0x8004efu;
}
