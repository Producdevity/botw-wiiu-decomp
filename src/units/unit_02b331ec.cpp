extern "C" int fn_02b3307c(void*);

extern "C" void fn_0379241c(void*, float);

extern "C" float data_101ace18;

extern "C" void fn_02b33194(int* state) {
    if (fn_02b3307c(state) != 0) {
        fn_0379241c((char*)state + 8, data_101ace18);
        if (*state == 0) {
            *state = 2;
        }
    }
}

extern "C" unsigned data_1050acf8;

extern "C" float data_1050acfc;

extern "C" float data_1050ad00;

extern "C" unsigned data_1050ad04;

extern "C" const float data_101ace1c;

extern "C" const float data_101ace20;

extern "C" void fn_02b331ec() {
    data_1050acf8 = 0;
    data_1050acfc = data_101ace1c;
    data_1050ad00 = data_101ace20;
    data_1050ad04 = 0x8004efu;
}
