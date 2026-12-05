extern "C" bool fn_02398b48(const unsigned char*) { return false; }

extern "C" float fn_02398b58(void* object) {
    char* field = (char*)object + 148;
    float value = **(float**)((char*)object + 20);
    return value * *(float*)field;
}

extern "C" const float data_100983c4;

extern "C" float fn_02398b6c(void* p) { return data_100983c4; }

extern "C" unsigned data_104bec84;

extern "C" float data_104bec88;

extern "C" float data_104bec8c;

extern "C" unsigned data_104bec90;

extern "C" const float data_100985b8;

extern "C" const float data_100985bc;

extern "C" void fn_02398b78() {
    data_104bec84 = 0;
    data_104bec88 = data_100985b8;
    data_104bec8c = data_100985bc;
    data_104bec90 = 0x8004efu;
}
