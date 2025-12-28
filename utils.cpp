#include <Windows.h>
#include <vector>
#include <Psapi.h>
#include <TlHelp32.h>

struct Processo {
    DWORD pid;
    std::string nome;
};

void listarProcessos(HWND hwnd) {
    std::vector<Processo> processos;
    HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (hSnapshot != INVALID_HANDLE_VALUE) {
        PROCESSENTRY32 pe;
        pe.dwSize = sizeof(PROCESSENTRY32);
        if (Process32First(hSnapshot, &pe)) {
            do {
                Processo p;
                p.pid = pe.th32ProcessID;
                p.nome = pe.szExeFile;
                processos.push_back(p);
            } while (Process32Next(hSnapshot, &pe));
        }
        CloseHandle(hSnapshot);
    }
    // Exibir processos em uma MessageBox ou ListBox
}

void listarJanelas(HWND hwnd) {
    EnumWindows([](HWND hwnd, LPARAM lParam) -> BOOL {
        char title[256];
        if (IsWindowVisible(hwnd) && GetWindowTextA(hwnd, title, 256)) {
            MessageBox(hwnd, title, "Janela", MB_OK);
        }
        return TRUE;
    }, 0);
}

void infoSistema(HWND hwnd) {
    MEMORYSTATUSEX memStatus;
    memStatus.dwLength = sizeof(MEMORYSTATUSEX);
    GlobalMemoryStatusEx(&memStatus);
    char info[256];
    sprintf_s(info, "Memória total: %llu MB\nMemória livre: %llu MB", memStatus.ullTotalPhys / (1024 * 1024), memStatus.ullAvailPhys / (1024 * 1024));
    MessageBox(hwnd, info, "Info do sistema", MB_OK);
}