extern "C" int fn_03b979d4(int value, void* object) { return *(int*)object; }

extern "C" int fn_03b979dc(int value, void* object) {
    return (*(unsigned short*)((char*)object + 6)) & 1;
}
