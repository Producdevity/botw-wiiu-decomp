extern "C" void fn_03605cf0(int);

extern "C" void fn_03602a90(void* object) { fn_03605cf0(*(int*)((char*)object + 156)); }

extern "C" void fn_03a28768(int);

extern "C" void fn_03602a98(void* object) {
    fn_03a28768(*(int*)(*(char**)((char*)object + 156) + 28));
}

extern "C" bool fn_03603498(void* p) { return false; }
