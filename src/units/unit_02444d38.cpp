extern "C" bool fn_02444d10(void* p) { return (*(unsigned char*)((char*)p + 4) >> 1) & 1; }

extern "C" int fn_02444d1c(void* object) { return (*(unsigned char*)((char*)object + 4)) & 1; }

extern "C" bool fn_02444d28(void* p) { return true; }

extern "C" bool fn_02444d30(void* p) { return true; }

extern "C" unsigned data_104c785c;

extern "C" float data_104c7860;

extern "C" float data_104c7864;

extern "C" unsigned data_104c7868;

extern "C" const float data_100b690c;

extern "C" const float data_100b6910;

extern "C" void fn_02444d38() {
    data_104c785c = 0;
    data_104c7860 = data_100b690c;
    data_104c7864 = data_100b6910;
    data_104c7868 = 0x8004efu;
}
