/*
 * OpenOver - steamwebhelper wrapper
 * SPDX-License-Identifier: LGPL-2.1-only
 *
 * Por qué existe:
 *   En macOS, bajo Wine, el navegador interno de Steam (CEF/Chromium, "steamwebhelper.exe")
 *   pinta la ventana en negro. Se arregla con --disable-gpu --single-process, pero steam.exe
 *   no reenvía esas opciones a steamwebhelper, así que pasarlas a steam.exe no sirve.
 *
 * Qué hace:
 *   OpenOver renombra el steamwebhelper.exe real a steamwebhelper_real.exe y pone este
 *   programa en su lugar. Este programa lanza el real con las opciones extra delante de las
 *   que Steam le pasó, espera a que termine y devuelve su código de salida.
 *
 *   Las opciones extra se pueden cambiar sin recompilar con la variable de entorno
 *   OPENOVER_CEF_FLAGS.
 *
 * Idea basada en el enfoque público de notpop/steam-on-m1-wine (MIT); código escrito de cero.
 *
 * Compilar:  x86_64-w64-mingw32-gcc -O2 -municode -mwindows -static \
 *              -o steamwebhelper.exe steamwebhelper-wrapper.c
 */

#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#include <windows.h>
#include <stdlib.h>
#include <wchar.h>

#define DEFAULT_FLAGS L"--disable-gpu --single-process"
#define REAL_NAME     L"steamwebhelper_real.exe"

/* Devuelve el resto de la línea de comandos sin el primer token (la ruta de este .exe). */
static const wchar_t *skip_argv0(const wchar_t *cmd)
{
    if (*cmd == L'"') {
        cmd++;
        while (*cmd && *cmd != L'"') cmd++;
        if (*cmd == L'"') cmd++;
    } else {
        while (*cmd && *cmd != L' ' && *cmd != L'\t') cmd++;
    }
    while (*cmd == L' ' || *cmd == L'\t') cmd++;
    return cmd;
}

int WINAPI wWinMain(HINSTANCE inst, HINSTANCE prev, LPWSTR args, int show)
{
    (void)inst; (void)prev; (void)args; (void)show;

    wchar_t self[MAX_PATH];
    DWORD n = GetModuleFileNameW(NULL, self, MAX_PATH);
    if (n == 0 || n >= MAX_PATH) return 1;
    wchar_t *slash = wcsrchr(self, L'\\');
    if (!slash) return 1;
    slash[1] = L'\0';

    wchar_t real[MAX_PATH];
    if (wcslen(self) + wcslen(REAL_NAME) >= MAX_PATH) return 1;
    wcscpy(real, self);
    wcscat(real, REAL_NAME);

    const wchar_t *flags = _wgetenv(L"OPENOVER_CEF_FLAGS");
    if (!flags || !*flags) flags = DEFAULT_FLAGS;
    const wchar_t *rest = skip_argv0(GetCommandLineW());

    size_t len = wcslen(real) + wcslen(flags) + wcslen(rest) + 8;
    wchar_t *line = (wchar_t *)calloc(len, sizeof(wchar_t));
    if (!line) return 1;
    _snwprintf(line, len, L"\"%ls\" %ls %ls", real, flags, rest);

    STARTUPINFOW si;
    PROCESS_INFORMATION pi;
    ZeroMemory(&si, sizeof si);
    si.cb = sizeof si;
    ZeroMemory(&pi, sizeof pi);

    if (!CreateProcessW(real, line, NULL, NULL, FALSE, 0, NULL, self, &si, &pi)) {
        free(line);
        return 2;
    }
    free(line);

    WaitForSingleObject(pi.hProcess, INFINITE);
    DWORD code = 0;
    GetExitCodeProcess(pi.hProcess, &code);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return (int)code;
}
