#include <windows.h>
#include <shellapi.h>

int ExecuteOperationA(
    HWND hwnd,
    UINT operation,
    const char* from,
    const char* to,
    FILEOP_FLAGS flags)
{
    SHFILEOPSTRUCTA op = {};

    op.hwnd = hwnd;
    op.wFunc = operation;
    op.pFrom = from;
    op.pTo = to;
    op.fFlags = flags;

    int result = SHFileOperationA(&op);

    if (result == 0 && !op.fAnyOperationsAborted)
    {
        MessageBoxA(
            hwnd,
            "Operation completed.",
            "SHFileOperationA",
            MB_OK | MB_ICONINFORMATION
        );
    }
    else
    {
        MessageBoxA(
            hwnd,
            "Operation failed or was cancelled.",
            "SHFileOperationA",
            MB_OK | MB_ICONWARNING
        );
    }

    return result;
}