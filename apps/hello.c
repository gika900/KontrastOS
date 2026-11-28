// hello.exe - Example KontrastOS .exe
// Build with: i686-w64-mingw32-gcc -nostdlib -o hello.exe hello.c
// Or: gcc -m32 -nostdlib -Wl,--subsystem,console -o hello.exe hello.c
// Syscall: kontrast_syscall(1, "text") prints via kernel
extern void kontrast_syscall(int num, const char* str);
int main() {
    kontrast_syscall(1, "Hello from hello.exe! Running on KontrastOS!\n");
    return 0;
}
