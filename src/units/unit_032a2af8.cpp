struct FastMutexSection;

extern "C" void* fn_0308e578(unsigned size);

extern "C" FastMutexSection* fn_030bb49c(FastMutexSection* storage);

extern "C" unsigned char data_102a34e0[];

extern "C" void* fn_032a0e7c(void* storage) {
    if (!storage) {
        storage = fn_0308e578(100);
        if (!storage)
            return storage;
    }
    *(const void**)((char*)storage) = data_102a34e0;
    fn_030bb49c((FastMutexSection*)((char*)storage + 4));
    {
        char* m1 = (char*)storage + 64;
        if (!m1)
            m1 = (char*)fn_0308e578(1);
        if (m1) {
            *(unsigned char*)(m1) = 0;
        }
    }
    *(unsigned*)((char*)storage + 68) = 0;
    {
        char* m2 = (char*)storage + 72;
        if (!m2)
            m2 = (char*)fn_0308e578(8);
        if (m2) {
            *(unsigned*)(m2) = 0;
            *(unsigned*)(m2 + 4) = 0;
        }
    }
    *(unsigned*)((char*)storage + 80) = 0;
    *(unsigned*)((char*)storage + 84) = 0;
    {
        char* m3 = (char*)storage + 88;
        if (!m3)
            m3 = (char*)fn_0308e578(8);
        if (m3) {
            *(unsigned*)(m3) = 0;
            *(unsigned*)(m3 + 4) = 0;
        }
    }
    *(unsigned*)((char*)storage + 96) = 0;
    return storage;
}

extern "C" void fn_030bb668(void*);

extern "C" void fn_030bb69c(void*);

extern "C" int fn_032a1d50(void*, int);

extern "C" void* fn_032a12a0(void* table, unsigned int key);

struct Opaque_fn_032a1ea0 {
    unsigned char padding_0[4];
    unsigned char lock[4];
};

extern "C" void* fn_032a1ea0(Opaque_fn_032a1ea0* table, int id) {
    void* lock = table->lock;
    fn_030bb668(lock);
    int key = id;
    int index = fn_032a1d50(table, key);
    void* result = 0;
    if (index != -1) {
        result = fn_032a12a0(table, index);
    }
    fn_030bb69c(lock);
    return result;
}
