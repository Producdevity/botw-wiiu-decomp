extern "C" void fn_02dbc4b0(void* p) { *((unsigned char*)p + 216) = 0; }

extern "C" void fn_02dbc4bc(void* p) { *((unsigned char*)p + 217) = 0; }

extern "C" void fn_02dbd610(void* object) {
    *(int*)((char*)object + 32) = 0;
    *(int*)((char*)object + 28) = -1;
}

extern "C" void fn_02dbd610(void*);

extern "C" void fn_02dbd624(int value) { fn_02dbd610((void*)value); }
