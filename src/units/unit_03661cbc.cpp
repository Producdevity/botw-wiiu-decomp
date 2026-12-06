struct Metadata {
    unsigned char unknown_0[280];
};

extern "C" void* fn_031cf5fc(Metadata*, const void*, const void*, const void*);

extern "C" void fn_031c85e8(void*, Metadata*, int, int);

extern "C" void fn_031cf8d0(void*, int);

extern "C" void* data_1046d3ac;

extern "C" const char data_10301864[];

extern "C" const char data_10301868[];

extern "C" void fn_0365f194(void) {
    void* manager = data_1046d3ac;
    if (manager != 0) {
        Metadata metadata;
        fn_031cf5fc(&metadata, data_10301868, data_10301868, data_10301864);
        fn_031c85e8(manager, &metadata, 0, 0);
        fn_031cf8d0(&metadata, 2);
    }
}

extern "C" float data_10301848;

extern "C" void fn_0365f204(void* object) { *(float*)((char*)object + 168) = data_10301848; }

extern "C" void fn_03661b3c(void* p, float v) { *(float*)((char*)p + 156) = v; }

extern "C" unsigned char fn_03661cb4(void* p) { return *((unsigned char*)p + 303); }
