/* Tabule pro Windows. Přibalenou stránku uloží do %LOCALAPPDATA%\Tabule a otevře ji v samostatném
   okně Edge nebo Chrome s vlastním úložištěm. Dokud okno nevidí, ukazuje, co se děje, a když se
   neotevře, nabídne běžný prohlížeč. Nikdy nesmí skončit potichu. */
#include <windows.h>
#include <shellapi.h>
#include <wchar.h>
#define N 2048
#define TITLE L"Tabule na kresl"
#define WAIT 12000
static wchar_t dir[N], file[N], url[N * 3], cmd[N * 6], browser[N], msg[N * 2];
static HWND win, text, bOpen, bClose; static HANDLE proc; static DWORD pid, started; static HINSTANCE inst;

static void logline(const wchar_t *t) {
  wchar_t p[N + 20]; char u[N * 6]; DWORD w; wcscpy(p, dir); wcscat(p, L"\\log.txt");
  HANDLE f = CreateFileW(p, FILE_APPEND_DATA, FILE_SHARE_READ, 0, OPEN_ALWAYS, 0, 0); if (f == INVALID_HANDLE_VALUE) return;
  int n = WideCharToMultiByte(CP_UTF8, 0, t, -1, u, sizeof u - 3, 0, 0) - 1; if (n > 0) { u[n++] = '\r'; u[n++] = '\n'; WriteFile(f, u, n, &w, 0); } CloseHandle(f);
}
static int exists(const wchar_t *p) { DWORD a = GetFileAttributesW(p); return a != INVALID_FILE_ATTRIBUTES && !(a & FILE_ATTRIBUTE_DIRECTORY); }
static int find(const wchar_t *exe, const wchar_t *sub) {
  wchar_t key[300] = L"Software\\Microsoft\\Windows\\CurrentVersion\\App Paths\\"; wcscat(key, exe);
  HKEY roots[] = { HKEY_CURRENT_USER, HKEY_LOCAL_MACHINE };
  for (int i = 0; i < 2; i++) { DWORD len = sizeof browser - 2; if (!RegGetValueW(roots[i], key, 0, RRF_RT_REG_SZ, 0, browser, &len)) {
    if (browser[0] == '"') { memmove(browser, browser + 1, sizeof browser - 2); wchar_t *q = wcschr(browser, '"'); if (q) *q = 0; }
    if (exists(browser)) return 1; } }
  const wchar_t *env[] = { L"ProgramFiles(x86)", L"ProgramFiles", L"ProgramW6432", L"LOCALAPPDATA" };
  for (int i = 0; i < 4; i++) { DWORD n = GetEnvironmentVariableW(env[i], browser, N - 200); if (n && n < N - 200) { wcscat(browser, sub); if (exists(browser)) return 1; } }
  return 0;
}
static void makeurl(void) { /* cesta -> file:///, ostatní znaky jako %XX v UTF-8 */
  static char u[N * 3]; int m = WideCharToMultiByte(CP_UTF8, 0, file, -1, u, sizeof u, 0, 0) - 1; wchar_t *o = url; wcscpy(o, L"file:///"); o += 8;
  for (int i = 0; i < m && o < url + N * 3 - 4; i++) { unsigned char b = (unsigned char)u[i];
    if (b == '\\') *o++ = '/'; else if ((b >= 'a' && b <= 'z') || (b >= 'A' && b <= 'Z') || (b >= '0' && b <= '9') || strchr("/:.-_~", b)) *o++ = b;
    else { const char *x = "0123456789ABCDEF"; *o++ = '%'; *o++ = x[b >> 4]; *o++ = x[b & 15]; } }
  *o = 0;
}
static int launch(void) {
  wcscpy(cmd, L"\""); wcscat(cmd, browser); wcscat(cmd, L"\" --app="); wcscat(cmd, url); wcscat(cmd, L" --user-data-dir=\""); wcscat(cmd, dir);
  wcscat(cmd, L"\\data\" --no-first-run --no-default-browser-check --start-maximized"); logline(cmd);
  STARTUPINFOW si = { sizeof si }; PROCESS_INFORMATION pi;
  if (!CreateProcessW(browser, cmd, 0, 0, FALSE, 0, 0, 0, &si, &pi)) return 0;
  CloseHandle(pi.hThread); proc = pi.hProcess; pid = pi.dwProcessId; return 1;
}
static BOOL CALLBACK look(HWND h, LPARAM out) {
  wchar_t t[200], c[60]; DWORD p; if (h == win || !IsWindowVisible(h)) return TRUE;
  GetWindowTextW(h, t, 200); GetClassNameW(h, c, 60); GetWindowThreadProcessId(h, &p);
  if (!wcsncmp(t, TITLE, wcslen(TITLE)) && (p == pid || !wcsncmp(c, L"Chrome_WidgetWin", 16) && !wcschr(t, '-'))) { *(HWND *)out = h; return FALSE; }
  return TRUE;
}
static void fail(const wchar_t *why) {
  KillTimer(win, 1); logline(why); wcscpy(msg, why); wcscat(msg, L"\n\nKlikni na „Otevřít v prohlížeči“, tabule tam funguje stejně."); SetWindowTextW(text, msg);
  ShowWindow(bOpen, SW_SHOW); ShowWindow(bClose, SW_SHOW); SetFocus(bOpen);
}
static void openhtml(void) {
  SHELLEXECUTEINFOW s = { sizeof s }; s.fMask = SEE_MASK_NOASYNC; s.hwnd = win; s.lpVerb = L"open"; s.lpFile = file; s.nShow = SW_SHOWNORMAL;
  if (ShellExecuteExW(&s)) { DestroyWindow(win); return; }
  wcscpy(msg, L"Ani to nevyšlo. Otevři prosím ručně tento soubor:\n\n"); wcscat(msg, file); SetWindowTextW(text, msg);
}
static LRESULT CALLBACK wp(HWND h, UINT m, WPARAM w, LPARAM l) {
  if (m == WM_TIMER) { HWND f = 0; EnumWindows(look, (LPARAM)&f);
    if (f) { logline(L"okno otevřeno"); SetForegroundWindow(f); DestroyWindow(h); }
    else if (GetTickCount() - started > WAIT) { DWORD c = 0; GetExitCodeProcess(proc, &c);
      if (c == STILL_ACTIVE) fail(L"Okno Tabule se zatím neukázalo."); else { static wchar_t t[120]; wsprintfW(t, L"Okno Tabule se neotevřelo (kód %lu).", c); fail(t); } }
    return 0; }
  if (m == WM_COMMAND) { if (LOWORD(w) == 1) openhtml(); if (LOWORD(w) == 2) DestroyWindow(h); return 0; }
  if (m == WM_CTLCOLORSTATIC) { SetBkMode((HDC)w, TRANSPARENT); return (LRESULT)GetSysColorBrush(COLOR_WINDOW); }
  if (m == WM_DESTROY) { PostQuitMessage(0); return 0; }
  return DefWindowProcW(h, m, w, l);
}
int WINAPI wWinMain(HINSTANCE h, HINSTANCE p, PWSTR c, int show) {
  inst = h; HDC dc = GetDC(0); int d = GetDeviceCaps(dc, LOGPIXELSX); ReleaseDC(0, dc);
#define S(x) MulDiv(x, d, 96)
  WNDCLASSEXW k = { sizeof k }; k.lpfnWndProc = wp; k.hInstance = h; k.hIcon = LoadIconW(h, MAKEINTRESOURCEW(1)); k.hCursor = LoadCursorW(0, (LPCWSTR)IDC_ARROW); k.hbrBackground = GetSysColorBrush(COLOR_WINDOW); k.lpszClassName = L"TabuleStart"; RegisterClassExW(&k);
  int W = S(460), H = S(230);
  win = CreateWindowExW(0, k.lpszClassName, L"Tabule", WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU, (GetSystemMetrics(SM_CXSCREEN) - W) / 2, (GetSystemMetrics(SM_CYSCREEN) - H) / 2, W, H, 0, 0, h, 0);
  HWND ic = CreateWindowExW(0, L"STATIC", 0, WS_CHILD | WS_VISIBLE | SS_ICON, S(20), S(22), 0, 0, win, 0, h, 0); SendMessageW(ic, STM_SETICON, (WPARAM)k.hIcon, 0);
  text = CreateWindowExW(0, L"STATIC", L"Tabule se spouští…", WS_CHILD | WS_VISIBLE, S(72), S(24), W - S(110), S(105), win, 0, h, 0);
  bOpen = CreateWindowExW(0, L"BUTTON", L"Otevřít v prohlížeči", WS_CHILD | WS_TABSTOP | BS_DEFPUSHBUTTON, S(72), S(138), S(190), S(36), win, (HMENU)1, h, 0);
  bClose = CreateWindowExW(0, L"BUTTON", L"Zavřít", WS_CHILD | WS_TABSTOP, S(274), S(138), S(110), S(36), win, (HMENU)2, h, 0);
  HFONT f = CreateFontW(-S(15), 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI"); HWND a[] = { text, bOpen, bClose }; for (int i = 0; i < 3; i++) SendMessageW(a[i], WM_SETFONT, (WPARAM)f, TRUE);
  ShowWindow(win, SW_SHOWNORMAL); SetForegroundWindow(win); UpdateWindow(win);

  DWORD n = GetEnvironmentVariableW(L"LOCALAPPDATA", dir, N - 60), got = 0; if (!n || n >= N - 60) GetTempPathW(N - 60, dir);
  if (dir[wcslen(dir) - 1] == '\\') dir[wcslen(dir) - 1] = 0;
  wcscat(dir, L"\\Tabule"); CreateDirectoryW(dir, 0); wcscpy(file, dir); wcscat(file, L"\\Tabule.html"); makeurl(); started = GetTickCount();
  HRSRC r = FindResourceW(h, MAKEINTRESOURCEW(100), (LPCWSTR)RT_RCDATA); DWORD len = r ? SizeofResource(h, r) : 0;
  HANDLE o = CreateFileW(file, GENERIC_WRITE, FILE_SHARE_READ, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
  if (o != INVALID_HANDLE_VALUE) { WriteFile(o, LockResource(LoadResource(h, r)), len, &got, 0); CloseHandle(o); }
  if ((!len || got != len) && !exists(file)) { MessageBoxW(win, L"Nejde zapsat soubor aplikace na disk. Možná to blokuje antivirus.", L"Tabule", MB_ICONERROR); return 1; }
  int ok = find(L"msedge.exe", L"\\Microsoft\\Edge\\Application\\msedge.exe") && launch();
  if (!ok) ok = find(L"chrome.exe", L"\\Google\\Chrome\\Application\\chrome.exe") && launch();
  if (ok) SetTimer(win, 1, 250, 0); else fail(L"Nenašel jsem Microsoft Edge ani Chrome.");
  MSG m; while (GetMessageW(&m, 0, 0, 0) > 0) if (!IsDialogMessageW(win, &m)) { TranslateMessage(&m); DispatchMessageW(&m); }
  return 0;
}
