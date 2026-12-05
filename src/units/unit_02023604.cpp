extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02af9174(void*, const void*);

extern "C" unsigned char data_10004a70[];

extern "C" unsigned char data_10004a50[];

extern "C" void* fn_0202358c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(80);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02af9174(storage, a);
    *(const void**)((char*)storage + 28) = data_10004a70;
    *(const void**)((char*)storage + 32) = data_10004a50;
    *(unsigned char*)((char*)storage + 76) = 0;
    return storage;
}

extern "C" unsigned data_1049998c;

extern "C" float data_10499990;

extern "C" float data_10499994;

extern "C" unsigned data_10499998;

extern "C" const float data_10004c20;

extern "C" const float data_10004c24;

extern "C" void fn_02023604() {
    data_1049998c = 0;
    data_10499990 = data_10004c20;
    data_10499994 = data_10004c24;
    data_10499998 = 0x8004efu;
}
