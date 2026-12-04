
#include <windows.h>
#include <string>
#include <fstream>

// ============================================================
// CONFIGURATION
// ============================================================

constexpr int HOTKEY_ID = 1;

constexpr UINT DEFAULT_HOTKEY_MODIFIERS = MOD_CONTROL | MOD_ALT;
constexpr UINT DEFAULT_HOTKEY_KEY = 'D';

constexpr wchar_t MUTEX_NAME[] =
    L"ToggleDesktopIcons_SingleInstance_Mutex";

constexpr wchar_t WINDOW_CLASS_NAME[] =
    L"ToggleDesktopIconsWindow";

constexpr wchar_t TOGGLE_MESSAGE_NAME[] =
    L"ToggleDesktopIcons_ToggleMessage";

constexpr wchar_t CONFIG_FILE_NAME[] =
    L"ToggleDesktopIcons.ini";

// ============================================================
// VARIABLES GLOBALES
// ============================================================

HANDLE g_mutex = nullptr;

HWND g_status = nullptr;

UINT g_toggleMessage = 0;

UINT g_currentModifiers = DEFAULT_HOTKEY_MODIFIERS;
UINT g_currentKey = DEFAULT_HOTKEY_KEY;

bool g_hotkeyRegistered = false;

// ============================================================
// RECHERCHE DES ICÔNES DU BUREAU
// ============================================================

HWND FindDesktopIcons()
{
    HWND progman = FindWindowW(L"Progman", nullptr);

    if (progman)
    {
        HWND shellView = FindWindowExW(
            progman,
            nullptr,
            L"SHELLDLL_DefView",
            nullptr
        );

        if (shellView)
            return shellView;
    }

    HWND workerW = nullptr;

    while ((workerW = FindWindowExW(
        nullptr,
        workerW,
        L"WorkerW",
        nullptr)))
    {
        HWND shellView = FindWindowExW(
            workerW,
            nullptr,
            L"SHELLDLL_DefView",
            nullptr
        );

        if (shellView)
            return shellView;
    }

    return nullptr;
}

// ============================================================
// BASCULER L'AFFICHAGE DES ICÔNES
// ============================================================

void ToggleDesktopIcons()
{
    HWND desktopIcons = FindDesktopIcons();

    if (!desktopIcons)
        return;

    SendMessageW(
        desktopIcons,
        WM_COMMAND,
        0x7402,
        0
    );
}

// ============================================================
// FICHIER DE CONFIGURATION
// ============================================================

std::wstring GetConfigPath()
{
    wchar_t appData[MAX_PATH]{};

    DWORD size = GetEnvironmentVariableW(
        L"APPDATA",
        appData,
        MAX_PATH
    );

    if (size == 0 || size >= MAX_PATH)
        return L"";

    return std::wstring(appData)
        + L"\\"
        + CONFIG_FILE_NAME;
}

bool LoadHotkey(UINT& modifiers, UINT& key)
{
    const std::wstring path = GetConfigPath();

    if (path.empty())
        return false;

    std::wifstream file(path.c_str());

    if (!file.is_open())
        return false;

    unsigned int savedModifiers = 0;
    unsigned int savedKey = 0;

    if (!(file >> savedModifiers >> savedKey))
        return false;

    constexpr UINT allowedModifiers =
        MOD_ALT | MOD_CONTROL | MOD_SHIFT | MOD_WIN;

    if (savedKey == 0 || savedKey > 0xFF)
        return false;

    if ((savedModifiers & ~allowedModifiers) != 0)
        return false;

    if (savedModifiers == 0)
        return false;

    modifiers = savedModifiers;
    key = savedKey;

    return true;
}

bool SaveHotkey(UINT modifiers, UINT key)
{
    const std::wstring path = GetConfigPath();

    if (path.empty())
        return false;

    std::wofstream file(path.c_str(), std::ios::trunc);

    if (!file.is_open())
        return false;

    file << modifiers << L'\n';
    file << key << L'\n';

    file.close();

    return !file.fail();
}

// ============================================================
// ENREGISTREMENT DU RACCOURCI
// ============================================================

bool RegisterDesktopHotkey(
    HWND hwnd,
    UINT modifiers,
    UINT key)
{
    if (!RegisterHotKey(
        hwnd,
        HOTKEY_ID,
        modifiers | MOD_NOREPEAT,
        key))
    {
        return false;
    }

    g_currentModifiers = modifiers;
    g_currentKey = key;
    g_hotkeyRegistered = true;

    return true;
}

// ============================================================
// FENÊTRE DE CONFIGURATION
// ============================================================

void SetConfigurationText(const wchar_t* text)
{
    if (g_status)
        SetWindowTextW(g_status, text);
}

bool IsModifierKey(UINT key)
{
    return key == VK_SHIFT
        || key == VK_CONTROL
        || key == VK_MENU
        || key == VK_LSHIFT
        || key == VK_RSHIFT
        || key == VK_LCONTROL
        || key == VK_RCONTROL
        || key == VK_LMENU
        || key == VK_RMENU
        || key == VK_LWIN
        || key == VK_RWIN;
}

UINT GetPressedModifiers()
{
    UINT modifiers = 0;

    if (GetKeyState(VK_CONTROL) & 0x8000)
        modifiers |= MOD_CONTROL;

    if (GetKeyState(VK_MENU) & 0x8000)
        modifiers |= MOD_ALT;

    if (GetKeyState(VK_SHIFT) & 0x8000)
        modifiers |= MOD_SHIFT;

    if ((GetKeyState(VK_LWIN) & 0x8000)
        || (GetKeyState(VK_RWIN) & 0x8000))
    {
        modifiers |= MOD_WIN;
    }

    return modifiers;
}

void TryRegisterNewHotkey(HWND hwnd, UINT key)
{
    if (IsModifierKey(key))
        return;

    UINT modifiers = GetPressedModifiers();

    if (modifiers == 0)
    {
        SetConfigurationText(
            L"Tu dois utiliser au moins une touche modificatrice : "
            L"Ctrl, Alt, Shift ou Windows.\n"
            L"Maintiens-la et appuie sur une autre touche."
        );

        return;
    }

    if (!RegisterDesktopHotkey(hwnd, modifiers, key))
    {
        SetConfigurationText(
            L"Impossible d'enregistrer ce raccourci.\n"
            L"Il est peut-etre deja utilise. Essaie une autre combinaison."
        );

        return;
    }

    // Sauvegarder le raccourci pour les prochains démarrages.
    if (!SaveHotkey(modifiers, key))
    {
        UnregisterHotKey(hwnd, HOTKEY_ID);
        g_hotkeyRegistered = false;

        SetConfigurationText(
            L"Impossible de sauvegarder le raccourci.\n"
            L"Verifie les droits d'acces au dossier AppData."
        );

        return;
    }

    SetConfigurationText(
        L"Raccourci enregistre avec succes !"
    );

    // La fenêtre n'est plus nécessaire.
    ShowWindow(hwnd, SW_HIDE);
}

// ============================================================
// PROCÉDURE DE FENÊTRE
// ============================================================

LRESULT CALLBACK WindowProc(
    HWND hwnd,
    UINT message,
    WPARAM wParam,
    LPARAM lParam)
{
    // --------------------------------------------------------
    // Création des éléments de la fenêtre
    // --------------------------------------------------------

    if (message == WM_CREATE)
    {
        g_status = CreateWindowExW(
            0,
            L"STATIC",
            L"",
            WS_CHILD | WS_VISIBLE | SS_LEFT,
            20,
            20,
            440,
            100,
            hwnd,
            nullptr,
            GetModuleHandleW(nullptr),
            nullptr
        );

        return 0;
    }

    // --------------------------------------------------------
    // Raccourci clavier enregistré
    // --------------------------------------------------------

    if (message == WM_HOTKEY)
    {
        if (wParam == HOTKEY_ID && g_hotkeyRegistered)
            ToggleDesktopIcons();

        return 0;
    }

    // --------------------------------------------------------
    // Demande provenant d'une seconde instance
    // --------------------------------------------------------

    if (g_toggleMessage != 0 && message == g_toggleMessage)
    {
        // Ne basculer que si le raccourci est réellement actif.
        if (g_hotkeyRegistered)
            ToggleDesktopIcons();

        return 0;
    }

    // --------------------------------------------------------
    // Capture d'un nouveau raccourci
    // --------------------------------------------------------

    if (message == WM_KEYDOWN || message == WM_SYSKEYDOWN)
    {
        if (!g_hotkeyRegistered)
        {
            // Ignorer les répétitions automatiques.
            if ((lParam & (1LL << 30)) == 0)
            {
                if (wParam == VK_ESCAPE)
                {
                    DestroyWindow(hwnd);
                    return 0;
                }

                TryRegisterNewHotkey(
                    hwnd,
                    static_cast<UINT>(wParam)
                );
            }

            return 0;
        }
    }

    // --------------------------------------------------------
    // Fermeture
    // --------------------------------------------------------

    if (message == WM_CLOSE)
    {
        DestroyWindow(hwnd);
        return 0;
    }

    if (message == WM_DESTROY)
    {
        if (g_hotkeyRegistered)
        {
            UnregisterHotKey(hwnd, HOTKEY_ID);
            g_hotkeyRegistered = false;
        }

        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcW(
        hwnd,
        message,
        wParam,
        lParam
    );
}

// ============================================================
// POINT D'ENTRÉE
// ============================================================

int WINAPI WinMain(
    HINSTANCE hInstance,
    HINSTANCE,
    LPSTR,
    int)
{
    // --------------------------------------------------------
    // 1. Créer le mutex
    // --------------------------------------------------------

    g_mutex = CreateMutexW(
        nullptr,
        TRUE,
        MUTEX_NAME
    );

    if (!g_mutex)
        return 1;

    const DWORD mutexError = GetLastError();

    // --------------------------------------------------------
    // 2. Enregistrer le message inter-instance
    // --------------------------------------------------------

    g_toggleMessage = RegisterWindowMessageW(
        TOGGLE_MESSAGE_NAME
    );

    if (g_toggleMessage == 0)
    {
        if (mutexError != ERROR_ALREADY_EXISTS)
            ReleaseMutex(g_mutex);

        CloseHandle(g_mutex);
        return 1;
    }

    // --------------------------------------------------------
    // 3. Une instance existe déjà
    // --------------------------------------------------------

    if (mutexError == ERROR_ALREADY_EXISTS)
    {
        HWND existingWindow = nullptr;

        // Attendre que la fenêtre de l'instance existante
        // soit disponible.
        for (int i = 0; i < 100; ++i)
        {
            existingWindow = FindWindowW(
                WINDOW_CLASS_NAME,
                nullptr
            );

            if (existingWindow)
                break;

            Sleep(10);
        }

        if (existingWindow)
        {
            PostMessageW(
                existingWindow,
                g_toggleMessage,
                0,
                0
            );
        }

        CloseHandle(g_mutex);
        return 0;
    }

    // --------------------------------------------------------
    // 4. Enregistrer la classe de fenêtre
    // --------------------------------------------------------

    WNDCLASSW windowClass{};

    windowClass.lpfnWndProc = WindowProc;
    windowClass.hInstance = hInstance;
    windowClass.lpszClassName = WINDOW_CLASS_NAME;

    if (!RegisterClassW(&windowClass))
    {
        ReleaseMutex(g_mutex);
        CloseHandle(g_mutex);
        return 1;
    }

    // --------------------------------------------------------
    // 5. Créer une fenêtre initialement invisible
    // --------------------------------------------------------

    HWND hwnd = CreateWindowExW(
        WS_EX_TOOLWINDOW,
        WINDOW_CLASS_NAME,
        L"Configuration du raccourci",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        500,
        180,
        nullptr,
        nullptr,
        hInstance,
        nullptr
    );

    if (!hwnd)
    {
        ReleaseMutex(g_mutex);
        CloseHandle(g_mutex);
        return 1;
    }

    // --------------------------------------------------------
    // 6. Charger le raccourci sauvegardé
    // --------------------------------------------------------

    UINT modifiers = DEFAULT_HOTKEY_MODIFIERS;
    UINT key = DEFAULT_HOTKEY_KEY;

    LoadHotkey(modifiers, key);

    // --------------------------------------------------------
    // 7. Essayer d'enregistrer le raccourci
    // --------------------------------------------------------

    if (!RegisterDesktopHotkey(hwnd, modifiers, key))
    {
        // Le raccourci est indisponible :
        // demander à l'utilisateur d'en choisir un autre.

        SetConfigurationText(
            L"Le raccourci clavier est indisponible.\n\n"
            L"Maintiens Ctrl, Alt, Shift ou Windows, "
            L"puis appuie sur une autre touche.\n\n"
            L"Appuie sur Echap pour quitter."
        );

        ShowWindow(hwnd, SW_SHOW);
        UpdateWindow(hwnd);
        SetForegroundWindow(hwnd);
    }

    // --------------------------------------------------------
    // 8. Boucle principale
    // --------------------------------------------------------

    MSG msg{};

    while (true)
    {
        BOOL result = GetMessageW(
            &msg,
            nullptr,
            0,
            0
        );

        if (result <= 0)
            break;

        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    // --------------------------------------------------------
    // 9. Nettoyage
    // --------------------------------------------------------

    if (IsWindow(hwnd))
        DestroyWindow(hwnd);

    ReleaseMutex(g_mutex);
    CloseHandle(g_mutex);

    return 0;
}
