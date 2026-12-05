#include <windows.h>
#include <shobjidl.h>
#include <shlobj.h>
#include <cwchar>

#define UNICODE
#define _UNICODE

#include <windows.h>
#include <shobjidl.h>
#include <shlobj.h>

#pragma comment(lib, "Ole32.lib")
#pragma comment(lib, "Shell32.lib")
#pragma comment(lib, "Uuid.lib")

int WINAPI wWinMain(
    HINSTANCE,
    HINSTANCE,
    PWSTR,
    int)
{
    HRESULT hr = CoInitializeEx(
        nullptr,
        COINIT_APARTMENTTHREADED
    );

    if (FAILED(hr))
        return 1;

    IFileOperation* operation = nullptr;
    IShellItem* source = nullptr;
    IShellItem* destination = nullptr;

    hr = CoCreateInstance(
        CLSID_FileOperation,
        nullptr,
        CLSCTX_INPROC_SERVER,
        IID_PPV_ARGS(&operation)
    );

    if (SUCCEEDED(hr))
    {
        hr = operation->SetOperationFlags(
            FOF_NOCONFIRMMKDIR
        );
    }

    if (SUCCEEDED(hr))
    {
        hr = SHCreateItemFromParsingName(
            L"C:\\Temp\\Example.txt",
            nullptr,
            IID_PPV_ARGS(&source)
        );
    }

    if (SUCCEEDED(hr))
    {
        hr = SHCreateItemFromParsingName(
            L"C:\\Temp\\Backup",
            nullptr,
            IID_PPV_ARGS(&destination)
        );
    }

    if (SUCCEEDED(hr))
    {
        hr = operation->CopyItem(
            source,
            destination,
            nullptr,
            nullptr
        );
    }

    if (SUCCEEDED(hr))
        hr = operation->PerformOperations();

    if (SUCCEEDED(hr))
    {
        BOOL aborted = FALSE;
        HRESULT check = operation->GetAnyOperationsAborted(&aborted);

        if (SUCCEEDED(check) && aborted)
            hr = HRESULT_FROM_WIN32(ERROR_CANCELLED);
    }

    if (source)
        source->Release();

    if (destination)
        destination->Release();

    if (operation)
        operation->Release();

    if (FAILED(hr))
    {
        wchar_t message[128];

        swprintf_s(
            message,
            L"Operation failed: 0x%08X",
            static_cast<unsigned int>(hr)
        );

        MessageBoxW(
            nullptr,
            message,
            L"IFileOperation",
            MB_OK | MB_ICONERROR
        );
    }

    CoUninitialize();

    return FAILED(hr) ? 1 : 0;
}