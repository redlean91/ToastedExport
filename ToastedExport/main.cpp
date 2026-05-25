#include <Windows.h>
#include <string>
#include <AviUtl\aviutl_exedit_sdk\aviutl.hpp>

#ifdef _DEBUG
constexpr BOOL isDebug = TRUE;
#else
constexpr BOOL isDebug = FALSE;
#endif

// TOAST STUFF
void ShowToast(const std::wstring& title, const std::wstring& message)
{
    std::wstring cmd =
        L"powershell -Command \""
        L"[Windows.UI.Notifications.ToastNotificationManager, Windows.UI.Notifications, ContentType = WindowsRuntime] > $null;"
        L"$template = [Windows.UI.Notifications.ToastTemplateType]::ToastText02;"
        L"$xml = [Windows.UI.Notifications.ToastNotificationManager]::GetTemplateContent($template);"
        L"$text = $xml.GetElementsByTagName('text');"
        L"$text.Item(0).AppendChild($xml.CreateTextNode('" + title + L"')) > $null;"
        L"$text.Item(1).AppendChild($xml.CreateTextNode('" + message + L"')) > $null;"
        L"$toast = [Windows.UI.Notifications.ToastNotification]::new($xml);"
        L"$notifier = [Windows.UI.Notifications.ToastNotificationManager]::CreateToastNotifier('AviUtl.ToastedExport');"
        L"$notifier.Show($toast);\"";

    _wsystem(cmd.c_str());
}


// ATTACHING DLL TO PROCESS
BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID)
{
    if (reason == DLL_PROCESS_ATTACH && isDebug)
    {
        ShowToast(L"ToastedExport", L"[STEP 1] Attached to process");
    }
    return TRUE;
}

// FORWARD DECLARATIONS
BOOL func_init(AviUtl::FilterPlugin *fp);
BOOL func_proc(AviUtl::FilterPlugin *, AviUtl::FilterProcInfo *);
BOOL func_WndProc(HWND, UINT, WPARAM, LPARAM, AviUtl::EditHandle *, AviUtl::FilterPlugin *);

// CALLBACKS
BOOL func_init(AviUtl::FilterPlugin *fp)
{
    if (isDebug)
    {
        ShowToast(
            L"ToastedExport",
            L"[STEP 2] func_init called");
    }
    return TRUE;
}

BOOL func_proc(AviUtl::FilterPlugin *, AviUtl::FilterProcInfo *)
{
    return TRUE;
}

BOOL func_WndProc(HWND hwnd, UINT message, WPARAM, LPARAM,
                  AviUtl::EditHandle* editp, AviUtl::FilterPlugin *)
{
    switch (message)
    {
    case AviUtl::detail::FilterPluginWindowMessage::Init:
    {
        if (isDebug)
        {
            ShowToast(L"ToastedExport", L"[STEP 3] Window Init");
        }
        return TRUE;
    }
    case AviUtl::detail::FilterPluginWindowMessage::SaveEnd:
    {
        if (editp && editp->output_filename)
        {
            std::wstring path =
                std::wstring(editp->output_filename,
                    editp->output_filename + strlen(editp->output_filename));

            ShowToast(L"Export completed!", path);
        }
        else
        {
            ShowToast(L"Export completed!", L"Unknown path");
        }

        return TRUE;
    }
        return FALSE;
    }
}

// FILTER TABLE
static AviUtl::FilterPlugin filter = {
    AviUtl::detail::FilterPluginFlag::AlwaysActive,
    300,
    200,
    "ToastedExport",

    0, nullptr, nullptr, nullptr, nullptr,
    0, nullptr, nullptr,

    func_proc,
    func_init,
    nullptr,
    nullptr,
    func_WndProc};

extern "C"
    __declspec(dllexport)
    AviUtl::FilterPlugin *
    GetFilterTable(void)
{
    // debug
    // MessageBoxA(NULL, "STEP 2 WORKS", "DEBUG", MB_OK);
    return &filter;
}