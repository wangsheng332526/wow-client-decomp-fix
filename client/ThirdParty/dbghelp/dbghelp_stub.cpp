// Minimal stub for dbghelp.dll Windows API.
// 
// Este arquivo implementa stubs para as funções dbghelp usadas pelo crash_log.cpp
// e MachineState.cpp. Em sistemas sem símbolos de debug (PDB), as funções
// simplesmente retornam valores que desativam a symbolização.
//
// Build: ativado quando WOWDECOMP_NO_DBGHELP=1 (ou automaticamente em ambientes sem PDB).

#include <windows.h>
#include <dbghelp.h>
#include <cstring>

extern "C" {

// SymInitialize - inicializa o motor de símbolos
BOOL WINAPI SymInitialize(HANDLE hProcess, PCSTR UserSearchPath, BOOL InheritAddressSpace) {
    (void)hProcess;
    (void)UserSearchPath;
    (void)InheritAddressSpace;
    // Simplesmente retornamos FALSE para indicar que não temos símbolos
    return FALSE;
}

// SymCleanup - limpa o motor de símbolos  
BOOL WINAPI SymCleanup(HANDLE hProcess) {
    (void)hProcess;
    return TRUE;
}

// SymSetOptions - define opções
DWORD WINAPI SymSetOptions(DWORD SymOptions) {
    // Retorna as opções padrão
    return 0;
}

// SymGetOptions - obtém opções
DWORD WINAPI SymGetOptions(void) {
    return 0;
}

// SymFromAddr - obtém nome de símbolo de endereço
BOOL WINAPI SymFromAddr(HANDLE hProcess, DWORD64 Address, PDWORD64 Displacement, PSYMBOL_INFO Symbol) {
    (void)hProcess;
    (void)Address;
    (void)Displacement;
    if (Symbol) {
        Symbol->SizeOfStruct = sizeof(SYMBOL_INFO);
        Symbol->MaxNameLen = 0;
        Symbol->Address = Address;
        Symbol->Type = 0;
        Symbol->Index = 0;
        Symbol->ModBase = 0;
        Symbol->Flags = 0;
        Symbol->Value = 0;
        Symbol->Value64 = 0;
        Symbol->Name = '\0';
    }
    return FALSE;
}

// SymGetLineFromAddr64 - obtém linha de código
BOOL WINAPI SymGetLineFromAddr64(HANDLE hProcess, DWORD64 Address, PDWORD64 Displacement, PIMAGEHLP_LINE64 Line) {
    (void)hProcess;
    (void)Address;
    (void)Displacement;
    if (Line) {
        Line->SizeOfStruct = sizeof(IMAGEHLP_LINE64);
        Line->LineAddress = Address;
        Line->LineNumber = 0;
        Line->FileName = NULL;
        Line->LowestAddress = 0;
        Line->HighestAddress = 0;
    }
    return FALSE;
}

// Symbol table access
PIMAGEHLP_SYMBOL64 WINAPI SymFunctionTableAccess64(HANDLE hProcess, DWORD64 AddrBase, DWORD64* Address) {
    return NULL;
}

PIMAGEHLP_SYMBOL64 WINAPI SymGetSymFromAddr64(HANDLE hProcess, DWORD64 Address, PDWORD64 Displacement, PIMAGEHLP_SYMBOL64 Symbol) {
    return NULL;
}

// Stack walking functions
BOOL WINAPI StackWalk64(WORD MachineType, HANDLE hProcess, HANDLE hThread, LP_STACKFRAME64* StackFrame, PVOID ContextRecord, PREAD_PROCESS_MEMORY_ROUTINE64 ReadMemoryRoutine, PFUNCTION_TABLE_ACCESS_ROUTINE64 FunctionTableAccessRoutine, PGET_MODULE_BASE_ROUTINE64 GetModuleBaseRoutine, PREAD_PROCESS_MEMORY_ROUTINE64 VirtualMemoryRoutine) {
    (void)MachineType;
    (void)hProcess;
    (void)hThread;
    (void)StackFrame;
    (void)ContextRecord;
    (void)ReadMemoryRoutine;
    (void)FunctionTableAccessRoutine;
    (void)GetModuleBaseRoutine;
    (void)VirtualMemoryRoutine;
    return FALSE;
}

// Module functions
DWORD64 WINAPI SymGetModuleBase64(HANDLE hProcess, DWORD64 Address) {
    return 0;
}

BOOL WINAPI SymGetModuleInfo64(HANDLE hProcess, DWORD64 Address, PMODULEINFO64 ModuleInfo) {
    return FALSE;
}

// SymEnumerateModules
BOOL WINAPI SymEnumerateModules64(HANDLE hProcess, PSYM_ENumerateModulesCallback64 EnumModulesCallback, PVOID UserData) {
    return FALSE;
}

BOOL WINAPI SymEnumerateModules(HANDLE hProcess, PSYM_ENumerateModulesCallback EnumModulesCallback, PVOID UserData) {
    return FALSE;
}

BOOL WINAPI SymEnumerateSymbols64(HANDLE hProcess, PCSTR SearchString, PSYM_ENumerateSymbolsCallback64 EnumSymbolsCallback, PVOID UserData) {
    return FALSE;
}

BOOL WINAPI SymEnumerateSymbols(HANDLE hProcess, PCSTR SearchString, PSYM_ENumerateSymbolsCallback EnumSymbolsCallback, PVOID UserData) {
    return FALSE;
}

// StackWalk (32-bit)
BOOL WINAPI StackWalk(
    DWORD dwMachineType,
    HANDLE hProcess,
    HANDLE hThread,
    LPSTACKFRAME* lpStackFrame,
    CONTEXT* lpContext,
    PREAD_PROCESS_MEMORY_ROUTINE64 pfnReadMemory,
    PFUNCTION_TABLE_ACCESS_ROUTINE64 pfnFunctionTableAccess,
    PGET_MODULE_BASE_ROUTINE64 pfnGetModuleBase,
    PREAD_PROCESS_MEMORY_ROUTINE64 pfnVirtualMemAccess
) {
    return FALSE;
}

// GetModuleBase (32-bit)
DWORD WINAPI SymGetModuleBase(HANDLE hProcess, DWORD dwAddr) {
    return 0;
}

// GetSymFromAddr (32-bit)
BOOL WINAPI SymGetSymFromAddr(HANDLE hProcess, DWORD dwAddr, PDWORD pdwDisplacement, PSYMBOL_INFO Symbol) {
    return FALSE;
}

// GetLineFromAddr (32-bit)
BOOL WINAPI SymGetLineFromAddr(HANDLE hProcess, DWORD dwAddr, PDWORD pdwDisplacement, PIMAGEHLP_LINE Line) {
    return FALSE;
}

// FunctionTableAccess (32-bit)
DWORD WINAPI SymFunctionTableAccess(HANDLE hProcess, DWORD dwAddr) {
    return 0;
}

// SymGetModInfo (32-bit)
BOOL WINAPI SymGetModuleInfo(HANDLE hProcess, DWORD dwAddr, PMODULEINFO ModInfo) {
    return FALSE;
}

// SymEnumerateModules (32-bit)
BOOL WINAPI SymEnumerateModules(HANDLE hProcess, PDWORD pdwAddr, PMODULEINFO ModInfo, DWORD* pdwCount) {
    return FALSE;
}

// MiniDumpWriteDump - escreve minidump
BOOL WINAPI MiniDumpWriteDump(
    HANDLE hProcess,
    DWORD ProcessId,
    HANDLE hFile,
    MINIDUMP_TYPE DumpType,
    PMINIDUMP_EXCEPTION_INFORMATION ExceptionParam,
    PMINIDUMP_USER_STREAM_INFORMATION UserStreamParam,
    PMINIDUMP_CALLBACK_INFORMATION CallbackParam
) {
    // Retorna FALSE para indicar que o minidump não foi gravado
    // Isso é okay para builds de desenvolvimento
    return FALSE;
}

} // extern "C"