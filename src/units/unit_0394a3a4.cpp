extern "C" void fn_03949e4c(void* object, int value, int index) {
    *(int*)((char*)object + 12) = value;
    *(int*)((char*)object + 16) = index;
}

extern "C" unsigned data_105956a8;

extern "C" float data_105956ac;

extern "C" float data_105956b0;

extern "C" unsigned data_105956b4;

extern "C" const float data_1033fbb4;

extern "C" const float data_1033fbb8;

extern "C" void fn_0394a3a4() {
    data_105956a8 = 0;
    data_105956ac = data_1033fbb4;
    data_105956b0 = data_1033fbb8;
    data_105956b4 = 0x8004efu;
}
