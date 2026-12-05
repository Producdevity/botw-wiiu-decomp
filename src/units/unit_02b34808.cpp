extern "C" void fn_02b34640(void* p) { *((unsigned char*)p + 40) = 0; }

extern "C" unsigned data_1050adbc;

extern "C" float data_1050adc0;

extern "C" float data_1050adc4;

extern "C" unsigned data_1050adc8;

extern "C" const float data_101ad060;

extern "C" const float data_101ad064;

extern "C" void fn_02b34808() {
    data_1050adbc = 0;
    data_1050adc0 = data_101ad060;
    data_1050adc4 = data_101ad064;
    data_1050adc8 = 0x8004efu;
}
