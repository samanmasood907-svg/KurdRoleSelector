#include <windows.h>
#include <string>
#include <vector>

typedef unsigned long long Hash;
typedef int Ped;
typedef int Player;

typedef void(*tScriptRegister)(HMODULE module, void(*LP_SCRIPT_MAIN)());
typedef void(*tScriptUnregister)(HMODULE module);
typedef void(*tNativeInit)(unsigned long long hash);
typedef void(*tNativePush64)(unsigned long long val);
typedef unsigned long long* (*tNativeCall)();
typedef void(*tScriptWait)(DWORD time);

tScriptRegister _scriptRegister = nullptr;
tScriptUnregister _scriptUnregister = nullptr;
tNativeInit _nativeInit = nullptr;
tNativePush64 _nativePush64 = nullptr;
tNativeCall _nativeCall = nullptr;
tScriptWait _scriptWait = nullptr;

void WAIT(DWORD ms) { if (_scriptWait) _scriptWait(ms); }

template<typename T>
void pushArg(T value) {
    unsigned long long val = 0;
    *(T*)&val = value;
    _nativePush64(val);
}

template<typename R, typename... Args>
R invoke(unsigned long long hash, Args... args) {
    _nativeInit(hash);
    int dummy[] = { 0, (pushArg(args), 0)... };
    (void)dummy;
    unsigned long long* res = _nativeCall();
    return *(R*)res;
}

template<typename... Args>
void invokeVoid(unsigned long long hash, Args... args) {
    _nativeInit(hash);
    int dummy[] = { 0, (pushArg(args), 0)... };
    (void)dummy;
    _nativeCall();
}

Hash GET_HASH_KEY(const char* str) { return invoke<Hash>(0xD24D37CC275948CC, str); }
bool IS_MODEL_IN_CDIMAGE(Hash model) { return invoke<bool>(0x35B9E0803292B641, model); }
bool IS_MODEL_VALID(Hash model) { return invoke<bool>(0xC0296A2EDF545E92, model); }
void REQUEST_MODEL(Hash model) { invokeVoid(0x963D27A58DF860AC, model); }
bool HAS_MODEL_LOADED(Hash model) { return invoke<bool>(0x98A4EB5D89A0C952, model); }
void SET_MODEL_AS_NO_LONGER_NEEDED(Hash model) { invokeVoid(0xE532F5D78798DAAB, model); }
Player PLAYER_ID() { return invoke<Player>(0x4F8644AF03D0E0D6); }
Ped PLAYER_PED_ID() { return invoke<Ped>(0xD80958FC74E988A6); }
void SET_PLAYER_MODEL(Player player, Hash model) { invokeVoid(0x00A1CADD00108836, player, model); }
void SET_PED_COMPONENT_VARIATION(Ped ped, int componentId, int drawableId, int textureId, int paletteId) { invokeVoid(0x262B14F48D29DE80, ped, componentId, drawableId, textureId, paletteId); }
void SET_PED_DEFAULT_COMPONENT_VARIATION(Ped ped) { invokeVoid(0x45EEE61580806D63, ped); }
void REMOVE_ALL_PED_WEAPONS(Ped ped, bool p1) { invokeVoid(0xF25DF915FA38C5F3, ped, p1); }
void GIVE_DELAYED_WEAPON_TO_PED(Ped ped, Hash weaponHash, int ammoCount, bool equipNow) { invokeVoid(0xB282DC6EBD803C75, ped, weaponHash, ammoCount, equipNow); }
void SET_ENTITY_COORDS(Ped entity, float x, float y, float z, bool xAxis, bool yAxis, bool zAxis, bool clearArea) { invokeVoid(0x06843DA7060A026B, entity, x, y, z, xAxis, yAxis, zAxis, clearArea); }
void SET_ENTITY_HEADING(Ped entity, float heading) { invokeVoid(0x8E2530AA8ADA980E, entity, heading); }
void CLEAR_PLAYER_WANTED_LEVEL(Player player) { invokeVoid(0xB302540597885499, player); }
void SET_MAX_WANTED_LEVEL(int maxWantedLevel) { invokeVoid(0xAA5F02DB48D704B9, maxWantedLevel); }
void DRAW_RECT(float x, float y, float width, float height, int r, int g, int b, int a) { invokeVoid(0x3A618A217E5154F0, x, y, width, height, r, g, b, a); }
void SET_TEXT_FONT(int fontType) { invokeVoid(0x66E0276CC5F6B9DA, fontType); }
void SET_TEXT_SCALE(float scale, float size) { invokeVoid(0x07C837F9A01C34C9, scale, size); }
void SET_TEXT_COLOUR(int red, int green, int blue, int alpha) { invokeVoid(0xBE6B23FFA53FB442, red, green, blue, alpha); }
void SET_TEXT_CENTRE(bool align) { invokeVoid(0xC02F4DBFB51D988B, align); }
void SET_TEXT_OUTLINE() { invokeVoid(0x2513DFB0FB8400FE); }
void BEGIN_TEXT_COMMAND_DISPLAY_TEXT(const char* text) { invokeVoid(0x25FBB336DF1804CB, text); }
void ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME(const char* text) { invokeVoid(0x6C188BE134E074AA, text); }
void END_TEXT_COMMAND_DISPLAY_TEXT(float x, float y) { invokeVoid(0xCD015E5BB0D96A57, x, y); }
void DISABLE_CONTROL_ACTION(int inputGroup, int control, bool disable) { invokeVoid(0xFE99B66D079CF6BC, inputGroup, control, disable); }
bool IS_DISABLED_CONTROL_JUST_PRESSED(int inputGroup, int control) { return invoke<bool>(0x91AEF906BCA88877, inputGroup, control); }
bool IsKeyJustUp(int key) {
    static bool keyStates[256] = { false };
    bool isDown = (GetAsyncKeyState(key) & 0x8000) != 0;
    if (!isDown && keyStates[key]) {
        keyStates[key] = false;
        return true;
    }
    keyStates[key] = isDown;
    return false;
}

void DrawCenteredText(std::string text, float x, float y, float scale, int r, int g, int b, bool outline = true) {
    SET_TEXT_FONT(0);
    SET_TEXT_SCALE(scale, scale);
    SET_TEXT_COLOUR(r, g, b, 255);
    SET_TEXT_CENTRE(true);
    if (outline) SET_TEXT_OUTLINE();
    BEGIN_TEXT_COMMAND_DISPLAY_TEXT("STRING");
    ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME(text.c_str());
    END_TEXT_COMMAND_DISPLAY_TEXT(x, y);
}

void DrawKurdistanFlagMenu(float x, float y, float width, float totalHeight) {
    float stripeHeight = totalHeight / 3.0f;
    DRAW_RECT(x, y - stripeHeight, width, stripeHeight, 237, 28, 36, 230);
    DRAW_RECT(x, y, width, stripeHeight, 255, 255, 255, 230);
    DRAW_RECT(x, y + stripeHeight, width, stripeHeight, 39, 138, 61, 230);
    DRAW_RECT(x, y, 0.025f, 0.035f, 254, 189, 17, 255);
}

void ApplyRole(std::string modelName, std::vector<Hash> weapons, int suitStyle = 0, bool isPolice = false) {
    Hash model = GET_HASH_KEY(modelName.c_str());
    if (IS_MODEL_IN_CDIMAGE(model) && IS_MODEL_VALID(model)) {
        REQUEST_MODEL(model);
        while (!HAS_MODEL_LOADED(model)) WAIT(0);

        SET_PLAYER_MODEL(PLAYER_ID(), model);
        Ped playerPed = PLAYER_PED_ID();

        if (suitStyle == 1) {
            SET_PED_COMPONENT_VARIATION(playerPed, 3, 1, 0, 0);
            SET_PED_COMPONENT_VARIATION(playerPed, 4, 10, 0, 0);
            SET_PED_COMPONENT_VARIATION(playerPed, 6, 10, 0, 0);
            SET_PED_COMPONENT_VARIATION(playerPed, 11, 10, 0, 0);
        } else if (suitStyle == 2) {
            SET_PED_COMPONENT_VARIATION(playerPed, 3, 1, 0, 0);
            SET_PED_COMPONENT_VARIATION(playerPed, 4, 10, 1, 0);
            SET_PED_COMPONENT_VARIATION(playerPed, 6, 10, 0, 0);
            SET_PED_COMPONENT_VARIATION(playerPed, 11, 10, 1, 0);
        } else {
            SET_PED_DEFAULT_COMPONENT_VARIATION(playerPed);
        }

        REMOVE_ALL_PED_WEAPONS(playerPed, true);
        for (Hash weapon : weapons) {
            GIVE_DELAYED_WEAPON_TO_PED(playerPed, weapon, 500, false);
        }

        if (isPolice) {
            SET_ENTITY_COORDS(playerPed, 425.1f, -979.5f, 30.7f, false, false, false, true);
            SET_ENTITY_HEADING(playerPed, 90.0f);
            CLEAR_PLAYER_WANTED_LEVEL(PLAYER_ID());
            SET_MAX_WANTED_LEVEL(0);
        } else {
            SET_MAX_WANTED_LEVEL(5);
        }

        SET_MODEL_AS_NO_LONGER_NEEDED(model);
    }
}

void ScriptMain() {
    bool menuOpen = true;
    int currentMenu = 0;
    int selectedIndex = 0;

    std::vector<std::string> mainMenu = { "1. POLICE", "2. GANG", "3. CIVIL (Hawlati)" };
    std::vector<std::string> policeMenu = { "Barewbari Police (Chief)", "Jegri Police (Deputy)", "Afsari Police (Officer)" };
    std::vector<std::string> gangMenu = { "Saroki Gang (Boss)", "Jegri Sarok (Underboss)", "Bodyguard" };

    while (true) {
        if (IsKeyJustUp(VK_F4)) {
            menuOpen = !menuOpen;
            currentMenu = 0;
            selectedIndex = 0;
        }

        if (menuOpen) {
            DISABLE_CONTROL_ACTION(0, 201, true);
            DISABLE_CONTROL_ACTION(0, 202, true);

            std::vector<std::string> activeList;
            std::string title = "";

            if (currentMenu == 0) {
                activeList = mainMenu;
                title = "KAM BASH HALDABZHERIT?";
            } else if (currentMenu == 1) {
                activeList = policeMenu;
                title = "JLI POLICE HALBZHERA";
            } else if (currentMenu == 2) {
                activeList = gangMenu;
                title = "JLI GANG HALBZHERA";
            }

            float centerX = 0.50f;
            float centerY = 0.25f;
            DrawKurdistanFlagMenu(centerX, centerY, 0.36f, 0.22f);
            DrawCenteredText(title, centerX, centerY - 0.095f, 0.42f, 255, 255, 255, true);

            for (size_t i = 0; i < activeList.size(); i++) {
                std::string prefix = (i == selectedIndex) ? "> " : "";
                float itemY = (centerY - 0.045f) + (i * 0.045f);
                if (i == selectedIndex) {
                    DrawCenteredText(prefix + activeList[i], centerX, itemY, 0.42f, 0, 0, 0, false);
                } else {
                    DrawCenteredText(activeList[i], centerX, itemY, 0.38f, 255, 255, 255, true);
                }
            }

            DrawCenteredText("[Up/Down] Jula | [A] Dagrtin | [X] Garanawa", centerX, centerY + 0.12f, 0.35f, 255, 255, 255, true);

            if (IsKeyJustUp(VK_DOWN) || IS_DISABLED_CONTROL_JUST_PRESSED(2, 187)) {
                selectedIndex = (selectedIndex + 1) % activeList.size();
            }
            if (IsKeyJustUp(VK_UP) || IS_DISABLED_CONTROL_JUST_PRESSED(2, 188)) {
                selectedIndex = (selectedIndex - 1 + activeList.size()) % activeList.size();
            }

            if (IsKeyJustUp(0x58) || IS_DISABLED_CONTROL_JUST_PRESSED(2, 202)) {
                if (currentMenu != 0) {
                    currentMenu = 0;
                    selectedIndex = 0;
                } else {
                    menuOpen = false;
                }
            }

            if (IsKeyJustUp(0x41) || IS_DISABLED_CONTROL_JUST_PRESSED(2, 201)) {
                if (currentMenu == 0) {
                    if (selectedIndex == 0) { currentMenu = 1; selectedIndex = 0; }
                    else if (selectedIndex == 1) { currentMenu = 2; selectedIndex = 0; }
                    else if (selectedIndex == 2) {
                        ApplyRole("a_m_y_business_02", {}, 0, false);
                        menuOpen = false;
                    }
                } else if (currentMenu == 1) {
                    if (selectedIndex == 0) {
                        ApplyRole("s_m_y_cop_01", { 0x1B06D571, 0x83BF0278, 0x678B81B1 }, 0, true);
                        menuOpen = false;
                    } else if (selectedIndex == 1) {
                        ApplyRole("s_m_y_hwaycop_01", { 0x1B06D571, 0x2BE6766B, 0x678B81B1 }, 0, true);
                        menuOpen = false;
                    } else if (selectedIndex == 2) {
                        ApplyRole("s_m_y_sheriff_01", { 0x1B06D571, 0x678B81B1 }, 0, true);
                        menuOpen = false;
                    }
                } else if (currentMenu == 2) {
                    if (selectedIndex == 0) {
                        ApplyRole("ig_bankman", { 0x99AEEB3B, 0xBFEFFF6D, 0x05FC3C11 }, 1, false);
                        menuOpen = false;
                    } else if (selectedIndex == 1) {
                        ApplyRole("g_m_m_armboss_01", { 0x1B06D571, 0x13532244 }, 2, false);
                        menuOpen = false;
                    } else if (selectedIndex == 2) {
                        ApplyRole("s_m_m_highsec_01", { 0x1B06D571, 0x1D073A89 }, 0, false);
                        menuOpen = false;
                    }
                }
            }
        }
        WAIT(0);
    }
}

BOOL APIENTRY DllMain(HMODULE hInstance, DWORD reason, LPVOID lpReserved) {
    if (reason == DLL_PROCESS_ATTACH) {
        HMODULE hScriptHook = GetModuleHandleA("ScriptHookV.dll");
        if (hScriptHook) {
            _scriptRegister = (tScriptRegister)GetProcAddress(hScriptHook, "?scriptRegister@@YAXPEAUHINSTANCE__@@P6AXXZ@Z");
            _scriptUnregister = (tScriptUnregister)GetProcAddress(hScriptHook, "?scriptUnregister@@YAXPEAUHINSTANCE__@@@Z");
            _nativeInit = (tNativeInit)GetProcAddress(hScriptHook, "?nativeInit@@YAX_K@Z");
            _nativePush64 = (tNativePush64)GetProcAddress(hScriptHook, "?nativePush64@@YAX_K@Z");
            _nativeCall = (tNativeCall)GetProcAddress(hScriptHook, "?nativeCall@@YAPEA_KXZ");
            _scriptWait = (tScriptWait)GetProcAddress(hScriptHook, "?scriptWait@@YAXK@Z");

            if (_scriptRegister) {
                _scriptRegister(hInstance, ScriptMain);
            }
        }
    } else if (reason == DLL_PROCESS_DETACH) {
        if (_scriptUnregister) {
            _scriptUnregister(hInstance);
        }
    }
    return TRUE;
}
