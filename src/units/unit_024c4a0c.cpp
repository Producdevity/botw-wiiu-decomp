extern "C" void fn_024c4a00(void* object, float x, float y) {
    *(float*)((char*)object + 188) = x;
    *(float*)((char*)object + 196) = y;
}

extern "C" unsigned data_104cb834;

extern "C" float data_104cb838;

extern "C" float data_104cb83c;

extern "C" unsigned data_104cb840;

extern "C" const float data_100c7ff8;

extern "C" const float data_100c7ffc;

extern "C" void fn_024c4a0c() {
    data_104cb834 = 0;
    data_104cb838 = data_100c7ff8;
    data_104cb83c = data_100c7ffc;
    data_104cb840 = 0x8004efu;
}
