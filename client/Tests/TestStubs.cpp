#include <cstdarg>
#include <cstdio>

// Stub de teste: a ConsolePrintf real mora em ConsoleClient.cpp (lib
// Console), que arrasta Gx/Gxu/Event/ConsoleBase inteiros para o link do
// wow_tests. Os testes nao exercitam esse caminho; imprime em stderr.
void ConsolePrintf(const char* format, ...) {
    if (!format) {
        return;
    }

    va_list args;
    va_start(args, format);
    vfprintf(stderr, format, args);
    va_end(args);
}
