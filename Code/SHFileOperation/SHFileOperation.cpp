#include <windows.h>
#include <shellapi.h>
#include <shlobj.h>
#include <commdlg.h>
#include <string>
#include <vector>

#pragma comment(lib, "Shell32.lib")
#pragma comment(lib, "Comdlg32.lib")

#define ID_COPY    1001
#define ID_MOVE    1002
#define ID_DELETE  1003
#define ID_RENAME  1004
#define ID_ABOUT   1005

std::wstring g_source;

// Select file
std::wstring SelectFile(HWND hwnd)
{
    wchar_t path[MAX_PATH] = {};

    OPENFILENAMEW ofn = {};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = hwnd;
    ofn.lpstrFilter = L"All files\0*.*\0";
    ofn.lpstrFile = path;
    ofn.nMaxFile = MAX_PATH;
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST;

    if (GetOpenFileNameW(&ofn))
        return path;

    return L"";
}

// SHFileOperationW
int ExecuteOperationW(
    HWND hwnd,
    UINT operation,
    const wchar_t* from,
    const wchar_t* to,
    FILEOP_FLAGS flags)
{
    SHFILEOPSTRUCTW op = {};

    op.hwnd = hwnd;
    op.wFunc = operation;
    op.pFrom = from;
    op.pTo = to;
    op.fFlags = flags;

    int result = SHFileOperationW(&op);

    if (result == 0 && !op.fAnyOperationsAborted)
        MessageBoxW(hwnd, L"Operation completed.",
            L"SHFileOperationW", MB_OK | MB_ICONINFORMATION);
    else
        MessageBoxW(hwnd, L"Operation failed or was cancelled.",
            L"SHFileOperationW", MB_OK | MB_ICONWARNING);

    return result;
}

// Copy
void CopyFileShell(HWND hwnd)
{
    if (g_source.empty())
        return;

    std::wstring destination = L"C:\\Temp\\Backup\\";

    std::vector<wchar_t> from(g_source.begin(), g_source.end());
    from.push_back(L'\0');
    from.push_back(L'\0');

    std::vector<wchar_t> to(destination.begin(), destination.end());
    to.push_back(L'\0');
    to.push_back(L'\0');

    ExecuteOperationW(
        hwnd, FO_COPY,
        from.data(), to.data(),
        FOF_NOCONFIRMMKDIR
    );
}

// Move
void MoveFileShell(HWND hwnd)
{
    if (g_source.empty())
        return;

    std::wstring destination = L"C:\\Temp\\Backup\\";

    std::vector<wchar_t> from(g_source.begin(), g_source.end());
    from.push_back(L'\0');
    from.push_back(L'\0');

    std::vector<wchar_t> to(destination.begin(), destination.end());
    to.push_back(L'\0');
    to.push_back(L'\0');

    ExecuteOperationW(
        hwnd, FO_MOVE,
        from.data(), to.data(),
        FOF_NOCONFIRMMKDIR
    );
}

// Delete to Recycle Bin
void DeleteFileShell(HWND hwnd)
{
    if (g_source.empty())
        return;

    std::vector<wchar_t> from(g_source.begin(), g_source.end());
    from.push_back(L'\0');
    from.push_back(L'\0');

    ExecuteOperationW(
        hwnd, FO_DELETE,
        from.data(), nullptr,
        FOF_ALLOWUNDO
    );
}

// Rename
void RenameFileShell(HWND hwnd)
{
    if (g_source.empty())
        return;

    size_t slash = g_source.find_last_of(L"\\/");

    std::wstring destination =
        g_source.substr(0, slash + 1) +
        L"RenamedFile.txt";

    std::vector<wchar_t> from(g_source.begin(), g_source.end());
    from.push_back(L'\0');
    from.push_back(L'\0');

    std::vector<wchar_t> to(destination.begin(), destination.end());
    to.push_back(L'\0');
    to.push_back(L'\0');

    ExecuteOperationW(
        hwnd, FO_RENAME,
        from.data(), to.data(),
        0
    );
}

// Button
void CreateButton(
    HWND hwnd,
    const wchar_t* text,
    int id,
    int x,
    int y)
{
    CreateWindowExW(
        0, L"BUTTON", text,
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        x, y, 220, 38,
        hwnd,
        (HMENU)(INT_PTR)id,
        GetModuleHandleW(nullptr),
        nullptr
    );
}

// Window
LRESULT CALLBACK WindowProc(
    HWND hwnd,
    UINT msg,
    WPARAM wParam,
    LPARAM lParam)
{
    switch (msg)
    {
    case WM_CREATE:
        CreateButton(hwnd, L"Select File", ID_ABOUT, 30, 25);
        CreateButton(hwnd, L"Copy File", ID_COPY, 30, 75);
        CreateButton(hwnd, L"Move File", ID_MOVE, 30, 125);
        CreateButton(hwnd, L"Delete File", ID_DELETE, 30, 175);
        CreateButton(hwnd, L"Rename File", ID_RENAME, 30, 225);
        return 0;

    case WM_COMMAND:
        switch (LOWORD(wParam))
        {
        case ID_ABOUT:
            g_source = SelectFile(hwnd);
            if (!g_source.empty())
                MessageBoxW(hwnd, g_source.c_str(),
                    L"Selected file", MB_OK);
            break;

        case ID_COPY:   CopyFileShell(hwnd); break;
        case ID_MOVE:   MoveFileShell(hwnd); break;
        case ID_DELETE: DeleteFileShell(hwnd); break;
        case ID_RENAME: RenameFileShell(hwnd); break;
        }
        return 0;

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// Entry point
int WINAPI wWinMain(
    HINSTANCE instance,
    HINSTANCE,
    PWSTR,
    int show)
{
    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = instance;
    wc.hCursor = LoadCursorW(nullptr, MAKEINTRESOURCEW(32512));
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = L"SHFileOperationDemo";

    if (!RegisterClassExW(&wc))
        return 1;

    HWND hwnd = CreateWindowExW(
        0,
        wc.lpszClassName,
        L"SHFileOperation Win32 Demo",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        310, 340,
        nullptr, nullptr, instance, nullptr
    );

    if (!hwnd)
        return 1;

    ShowWindow(hwnd, show);

    MSG msg = {};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0)
    {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    return (int)msg.wParam;
}