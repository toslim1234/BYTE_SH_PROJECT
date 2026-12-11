#include "main.h"

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
#include <dirent.h>
#include <pthread.h>
#include <sys/socket.h>
#include <sys/syscall.h>
#include <sys/mman.h>
#include <sys/uio.h>
#include <malloc.h>
#include <math.h>
#include <thread>
#include <iostream>
#include <sys/stat.h>
#include <errno.h>
#include <netdb.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <iostream>
#include <locale>
#include <string>
#include <codecvt>
#include <dlfcn.h>
#include <fstream>
#include <stdarg.h>
#include <chrono>
#include "include.h"
#include "macros.h"   // provides O() = OBFUSCATE() for compile-time string encryption
#include "Vector2.h"

// WriteLog removed from here because it's already implemented below

#include "Vector3.h"
#include "Quaternion.h"

#include <sstream>
#include "Memory/Memory.h"
#include "external/json.hpp"
#include "offset.h"
#include "aimbot_drag.h"
#include "kiw_auth.h"
#include "anti_crack.h"  // Anti-crack protection layer

#include <fstream>
#include <cstdarg>

#include <GLES3/gl3.h>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include "icon_weapon.h"

/* ── WriteLog ENABLED (uji offset runtime) ──────────────── */
void WriteLog(const char* fmt, ...) {
    char buffer[512];

    va_list args;
    va_start(args, fmt);
    vsnprintf(buffer, sizeof(buffer), fmt, args);
    va_end(args);

    const char* path = "/sdcard/meulog.txt";
    std::ofstream logFile;
    logFile.open(path, std::ios::app);
    if (logFile.is_open()) {
        logFile << buffer << "\n";
        logFile.close();
    }
}

#include "offset_validator.h"

static bool g_offsetValidationDone = false;

// Target game selection: 1 = Free Fire MAX, 2 = Free Fire Original
static int g_selectedGame = 1;

static std::string GetTargetPackage() {
    return (g_selectedGame == 1) ? SO("com.dts.freefiremax") : SO("com.dts.freefireth");
}

static std::string GetTargetObbPath() {
    return (g_selectedGame == 1)
        ? SO("/sdcard/Android/obb/com.dts.freefiremax/")
        : SO("/sdcard/Android/obb/com.dts.freefireth/");
}

static const char* GetTargetDisplayName() {
    return (g_selectedGame == 1) ? "Free Fire MAX" : "Free Fire Original";
}

static const char* GetTargetOffsetLabel() {
    return (g_selectedGame == 1) ? "offset_ffmax.h (Offsets_FFMax)" : "offset_ff.h (Offsets_FF)";
}

bool main_thread_flag = true;

using namespace Memory;

int abs_ScreenX = 0;

int abs_ScreenY = 0;

bool iMagee = true;
bool IsAimLongAim = false;

struct AimStruct
{
    Vector3 ObjAim;  
	Vector3 MyObjAim;
    float ScreenDistance = 0;
    float WodDistance = 0; 
}Aim[100];

int findminat()
{
    float min = NumIo[3];
    int minAt = 999;
    // Gunakan AimCount (jumlah enemy yang sudah diisi ke Aim[]) bukan MaxPlayerCount yang tak pernah diset
    for (int i = 0; i < AimCount; i++)
    {
        if (Aim[i].ScreenDistance < min && Aim[i].ScreenDistance != 0)
        {
            min = Aim[i].ScreenDistance;
            minAt = i;
        }
    }
    if (minAt == 999)
    {
        Gmin = -1;
        return -1;
    }
    Gmin = minAt;   
    WorldDistance = Aim[minAt].WodDistance;
    return minAt;
}
float pos = 0.51;

ImColor TouchingColor = ImColor(255, 0, 0, 150);

void AimBotAuto()
{   
    bool isDown = false;
    double leenx = 0.0f;
    double leeny = 0.0f;     
    double de = 1.5f;
   
    double tx = NumIo[5], ty = NumIo[6];
    float SpeedMin = 2.0f;

    double w = 0.0f, h = 0.0f, cmp = 0.0f;
    double ScreenX = abs_ScreenX, ScreenY = abs_ScreenY;
    double ScrXH = ScreenX / 2.0f;
    double ScrYH = ScreenY / 2.0f;
    static float TargetX = 0;
    static float TargetY = 0;
    
    Vector3A obj;
    
    float NowCoor[3];
   
    while (1)
    {		
		usleep(1000000 / 120);
		
		ImGuiIO& iooi = ImGui::GetIO();
		
		if (DrawIo[21] && iooi.MouseDown[0] && iooi.MousePos.x <= NumIo[6] + NumIo[7] && iooi.MousePos.y <= abs_ScreenY - NumIo[5] + NumIo[7] && iooi.MousePos.x >= NumIo[6] - NumIo[7] && iooi.MousePos.y >= abs_ScreenY - NumIo[5] - NumIo[7])
        {           
        	usleep(30000);      
            if (DrawIo[21] && iooi.MouseDown[0] && iooi.MousePos.x <= NumIo[6] + NumIo[7] && iooi.MousePos.y <= abs_ScreenY - NumIo[5] + NumIo[7] && iooi.MousePos.x >= NumIo[6] - NumIo[7] && iooi.MousePos.y >= abs_ScreenY - NumIo[5] - NumIo[7])
        	{
           		while (DrawIo[21] && iooi.MouseDown[0] && iooi.MousePos.x <= NumIo[6] + NumIo[7] && iooi.MousePos.y <= abs_ScreenY - NumIo[5] + NumIo[7] && iooi.MousePos.x >= NumIo[6] - NumIo[7] && iooi.MousePos.y >= abs_ScreenY - NumIo[5] - NumIo[7])
                {			
    				NumIo[6] = iooi.MousePos.x;
                    NumIo[5] = abs_ScreenY - iooi.MousePos.y;
					TouchingColor = ImColor(0, 220, 0, 150);
    				usleep(500);           				
                }		
				TouchingColor = ImColor(255, 0, 0, 150);
            }
        }
	
    
        
        if (!DrawIo[20])
        {           
			IsAimLongAim = false;
	        if (isDown == true)
            {
				usleep(1000);
                tx = NumIo[5], ty = NumIo[6];
                Touch_Up(6);
                isDown = false;
            }
            usleep(NumIo[9] * 1000);
            continue;
        }

        findminat();
        if (Gmin == -1)
        {          
			IsAimLongAim = false;
            if (isDown == true)
            {
				usleep(1000);
                tx = NumIo[5], ty = NumIo[6];
                Touch_Up(6);
                isDown = false;
            }
            usleep(NumIo[9] * 1000);
            continue;
        }
		
        // FIX: Aim at head position (1.7f height)
        obj.X = Aim[Gmin].ObjAim.x;
        obj.Y = Aim[Gmin].ObjAim.z + 1.7f;
        obj.Z = Aim[Gmin].ObjAim.y;
        
        float cameras = matrix[3] * obj.X + matrix[7] * obj.Y + matrix[11] * obj.Z + matrix[15];
        Vector2A vpvp = WorldToScreen(obj,matrix,cameras);      
		float AimDs = sqrt(pow(px - vpvp.X, 2) + pow(py - vpvp.Y, 2));
		
        zm_y = vpvp.X;     
        zm_x = ScreenX - vpvp.Y;        
			
		if (zm_x == 0 && zm_y == 0)
		{
			if (isDown == true)
            {
                tx = NumIo[5], ty = NumIo[6];
                Touch_Up(8);
                isDown = false;
            }
            usleep(NumIo[9] * 1000);
            continue;
		}
		
		if (ToReticleDistance > NumIo[3])
		{
			if (isDown == true)
            {
                tx = NumIo[5], ty = NumIo[6];
                Touch_Up(8);
                isDown = false;
            }
            usleep(NumIo[9] * 1000);
            continue;
		}
		
        if (zm_x <= 0 || zm_x >= ScreenX || zm_y <= 0 || zm_y >= ScreenY)
        {          
            if (isDown == true)
            {
                tx = NumIo[5], ty = NumIo[6];
                Touch_Up(8);
                isDown = false;
            }
            usleep(NumIo[9] * 1000);
            continue;
        }
                         
        if (AimCount > 0)
        {                                
            if (isDown == false)
            {
                Touch_Down(8,(int)tx, (int)ty);
                isDown = true;
            }
			
			float Aimspeace = NumIo[4];

            if (zm_x > ScrXH)
            {
                TargetX = -(ScrXH - zm_x);
                TargetX /= Aimspeace;                                       
                if (TargetX + ScrXH > ScrXH * 2)
                    TargetX = 0;
            }
            if (zm_x < ScrXH)
            {
                TargetX = zm_x - ScrXH;
                TargetX /= Aimspeace;             
                if (TargetX + ScrXH < 0)
                    TargetX = 0;
            }
            if (zm_y > ScrYH)
            {
                TargetY = -(ScrYH - zm_y);
                TargetY /= Aimspeace;              
                if (TargetY + ScrYH > ScrYH * 2)
                    TargetY = 0;
            }
            if (zm_y < ScrYH)
            {
                TargetY = zm_y - ScrYH;
                TargetY /= Aimspeace;              
                if (TargetY + ScrYH < 0)
                  TargetY = 0;
            }
            
            if (TargetY >= 35 || TargetX >= 35 || TargetY <= -35 || TargetX <= -35)
            {
                if (isDown == true)
                {
                    tx = NumIo[5], ty = NumIo[6];
                    Touch_Up(8);
                    isDown = false;
                }
                usleep(NumIo[9] * 1000);
                continue;
            }           		
            tx += TargetX;
            ty += TargetY;		
			
            if (tx >= NumIo[5] + NumIo[7] || tx <= NumIo[5] - NumIo[7] || ty >= NumIo[6] + NumIo[7] || ty <= NumIo[6] - NumIo[7])
            {
                tx = NumIo[5], ty = NumIo[6];
                Touch_Up(8);
                Touch_Down(8,(int)tx, (int)ty);
            } 
			
           	Touch_Move(8,(int)tx, (int)ty);
		}
		else
		{
			if (isDown == true)
            {
                tx = NumIo[5], ty = NumIo[6];
                Touch_Up(8);
                isDown = false;
            }
            usleep(NumIo[9] * 1000);
            continue;
		}
		
        usleep(NumIo[9] * 1000);
    }
}

bool drawBox;
bool drawLine = false;
bool drawHealth;
bool drawDistance;	
bool drawSkeleton = false; // ── ESP SKELETON ──
int  espColorIndex = 2;    // 0=Putih 1=Merah 2=Hijau 3=Biru 4=Kuning 5=Cyan 6=Orange 7=Pink 8=Ungu 9=Emas
int setBox;
float screenX = 2460;
float screenY = 1080;
int teamfuck;
float screendia = 2;
char PlayerName2[100]; 
bool getBull;
int getss;
bool isMatch;
int enemyCount;
int removes;
long Team1 = 0;
long Team2 = 0;
long Team3 = 0;
int ab = 0;

float disEsp= 285,disAim = 285;
int TeamType;
bool shuriken = false; // ── SHURIKEN (INF DAMAGE) ──
bool aimbotDrag    = false;    // ── AIMBOT DRAG ──
bool adIgnoreKnock = true;

// ── SILENT AIM & AIMBOT SETTINGS (TERPADU) ──
bool  silentAim          = false;    // Silent Aim FOV (lama)
bool  silent360Enable    = false;    // Silent Aim 360 (baru, tembus semua arah tanpa FOV)
bool  aimbotRageEnable   = false;    // Aimbot Rage FOV (baru, auto lock kamera & collider)
bool  silentIgnoreKnock  = true;     // SATU ignore knock untuk semua fitur aimbot
int   silentMode         = 1;        // 0=Body, 1=Legit, 2=Head (untuk Silent Aim lama)
int   silent360Mode      = 2;        // 0=Body, 1=Legit, 2=Head (untuk Silent 360 baru)
float silentFov          = 150.0f;   // SATU FOV radius untuk Silent Aim & Aimbot Rage
float silentMaxDist      = 300.0f;   // SATU Max Distance untuk Silent Aim, 360, & Rage
int   aimbotRageSmooth   = 0;        // HANYA 1 settingan Rage: Aim Smooth (0 - 100)
bool  showFovCircle      = false;

// ── BUFFER MUSUH UNTUK AIMBOT RAGE (EXTERNALKIW PORT) ──
static uintptr_t rageEnemyList[100];
static float     rageEnemyDists[100];
static int       rageEnemyCount = 0;

// ── DNS BYPASS ──
bool enableDNSRedirect = false;
bool dnsBypassActive   = false;
static std::atomic<bool> g_bypassWorking{false};   // sedang proses di background
static std::atomic<bool> g_bypassPending{false};   // hasil pending dari thread
static std::atomic<bool> g_bypassPendingVal{false};

// ── EXIT PROGRAM (graceful background exit) ──
static std::atomic<bool> g_exitRequested{false};   // user tekan exit
static std::atomic<int>  g_exitStage{0};           // 0=idle 1=stop_cheat 2=kill_game 3=bypass_off 4=done

// ── PASTE KEY (GLOBAL agar lambda thread bisa akses tanpa capture) ──
static std::atomic<bool> g_pastePending{false};    // thread selesai, ada hasil
static char              g_pasteResult[256] = "";  // hasil clipboard dari thread
static std::atomic<int>  g_pasteStatus{0};         // 0=idle 1=processing 2=success 3=failed

// ── AUTH SYSTEM (SUPABASE) ──
// g_authStatus: 0=idle 1=success 2=invalid 3=expired 4=banned 5=max_device 6=server_error 7=processing
static std::atomic<int>  g_authStatus{0};
static std::atomic<bool> g_authPending{false};
static char              g_authMsg[256] = "";
static char              g_authReason[64] = ""; // reason dari server: "invalid","expired","banned","max_device"
static bool              g_autoLoginChecked = false;

// ── GAME TIMER ──
// 0=Top-Left 1=Top-Right 2=Bottom-Left 3=Bottom-Right
int  timerCorner       = 1;
static std::chrono::steady_clock::time_point timerStart = std::chrono::steady_clock::now();

struct PlayerInfo {
    float distance;
    long addr;
};

std::string toHexadecimal(int decimalNumber) {
    std::string hexadecimal = "";
    char digits[] = "0123456789ABCDEF";
    while (decimalNumber > 0) {
        int remainder = decimalNumber % 16;
        hexadecimal = digits[remainder] + hexadecimal;
        decimalNumber /= 16;
    }
    return hexadecimal.empty() ? "0" : hexadecimal;
}
int xxxx;

bool compareDistance(const PlayerInfo& a, const PlayerInfo& b) {
    return a.distance < b.distance;
}
float fieldv;

long teammm,myteam;
float radiansToDegrees(float radians) {
    return radians * (180.0 / M_PI);
}
float nearestEnemy = 999999.f;
Vector3A CalcAngle(Vector3A src, Vector3A dst, Vector3A result) {
    result.X = dst.X - src.Z;
    result.Y = dst.Y - src.Y;
    result.Z = dst.Z - src.Z;
    return result;
}

void GetProses(){
/* printf("\n[=] Memulai Debugging Log [=]\n"); */
/* WriteLog("[+] Memulai Debugging Log"); */

    std::string targetPkg = GetTargetPackage();
    pid = getPID(targetPkg.c_str());
    g_pid = pid;
    /* WriteLog("[+] PID: %d", pid); */

    // FIX: libil2cpp.so has multiple ELF segments in memory on 64-bit devices.
    // We must find the correct one by testing the GameFacade offset.
    char mapsPath[64];
    snprintf(mapsPath, sizeof(mapsPath), "/proc/%d/maps", pid);
    FILE* maps = fopen(mapsPath, "r");
    uintptr_t elf1 = 0, elf2 = 0, elf3 = 0;
    if (maps) {
        char line[512];
        while (fgets(line, sizeof(line), maps)) {
            if (strstr(line, O("libil2cpp.so"))) {
                uintptr_t start = 0;
                sscanf(line, O("%lx"), &start);
                // Check if it's an ELF header (7F 45 4C 46) + EI_CLASS (byte 4: 1=32bit, 2=64bit)
                unsigned char magic[5];
                Memory::ProcessRead(start, magic, 5, pid);
                if (magic[0] == 0x7F && magic[1] == 'E' && magic[2] == 'L' && magic[3] == 'F') {
                    if (elf1 == 0) {
                        elf1 = start;
                        Is32Bit = (magic[4] == 1); // auto-detect ABI dari ELF class
                        WriteLog("[+] ELF class terdeteksi: %s", Is32Bit ? "32-bit (armeabi-v7a)" : "64-bit (arm64-v8a)");
                    }
                    else if (elf2 == 0) elf2 = start;
                    else if (elf3 == 0) elf3 = start;
                }
            }
        }
        fclose(maps);
    }
    
    /* WriteLog("[+] Found ELFs: elf1=0x%lx, elf2=0x%lx, elf3=0x%lx", elf1, elf2, elf3); */

    Offsets::SetupGameOffsets(targetPkg);

    // Ambang validasi pointer mengikuti ABI: 32-bit < 4GB, 64-bit di atas 4GB
    uintptr_t minPtr = Is32Bit ? 0x1000000ULL : 0x100000000ULL;

    uintptr_t testOffsets[] = {elf1, elf2, elf3};
    il2cpp = 0;
    for (int i = 0; i < 3; i++) {
        if (testOffsets[i] == 0) continue;
        uintptr_t slot1 = ReadPtr(testOffsets[i] + Offsets::InitBase);
        uintptr_t gameFacade = slot1;
        // 32-bit: InitBase butuh double-dereference (struktur 32-bit)
        if (Offsets::InitBaseDoubleDeref && slot1 > minPtr) {
            uintptr_t inner = ReadPtr(slot1);
            if (inner > minPtr) gameFacade = inner;
        }
        /* WriteLog("[+] Testing elf%d + 0x%lx = 0x%lx", i+1, Offsets::InitBase, gameFacade); */
        
        // Validasi pointer sesuai arsitektur proses (32/64 otomatis)
        if (gameFacade > minPtr) {
            il2cpp = testOffsets[i];
            /* WriteLog("[+] Selected elf%d as true base!", i+1); */
            break;
        }
    }
    if (il2cpp == 0) {
        /* WriteLog("[+] All tests failed. Defaulting to elf1"); */
        il2cpp = elf1; // Fallback
    }

    /* WriteLog("[+] libil2cpp.so base: %lx", il2cpp); */
    /* WriteLog("[+] Game offsets setup for com.dts.freefiremax"); */
    }

void DrawCircleFilled(int x, int y, int radius, ImVec4 color, int segments) {
    ImGui::GetForegroundDrawList()->AddCircleFilled(ImVec2(x, y), radius,
                                                 ImGui::ColorConvertFloat4ToU32(color), segments);
}

void DrawLine(int x1, int y1, int x2, int y2, int size) {
    ImVec4 redColor = ImVec4(1.0f, 0.0f, 0.0f, 1.0f); // merah penuh
    ImGui::GetForegroundDrawList()->AddLine(
        ImVec2(x1, y1),
        ImVec2(x2, y2),
        ImGui::ColorConvertFloat4ToU32(redColor),
        size
    );
}

void DrawRect(int x, int y, int w, int h, ImVec4 color, int size) {
    ImGui::GetForegroundDrawList()->AddRect(ImVec2(x, y), ImVec2(x + w, y + h),
                                         ImGui::ColorConvertFloat4ToU32(color), 0.0f, 0, size); // No curve
}

void DrawRectFilled(int x, int y, int w, int h, ImVec4 color) {
    ImGui::GetForegroundDrawList()->AddRectFilled(ImVec2(x, y), ImVec2(x + w, y + h),
                                               ImGui::ColorConvertFloat4ToU32(color), 0.0f, 0); // No curve
}

void DrawCircle(int x, int y, float radius, ImVec4 color, int segments, int thickness) {
    ImGui::GetForegroundDrawList()->AddCircle(ImVec2(x, y), radius,
                                           ImGui::ColorConvertFloat4ToU32(color), segments,
                                           thickness);
}

void DrawTriangleFilled(int x1, int y1, int x2, int y2, int x3, int y3, ImVec4 Color, int T) {
    ImGui::GetForegroundDrawList()->AddTriangleFilled(ImVec2(x1, y1), ImVec2(x2, y2), ImVec2(x3, y3),
                                                   ImGui::ColorConvertFloat4ToU32(Color));
}

void DrawTriangle(int x1, int y1, int x2, int y2, int x3, int y3, ImVec4 Color, int T) {
    ImGui::GetForegroundDrawList()->AddTriangleFilled(ImVec2(x1, y1), ImVec2(x2, y2), ImVec2(x3, y3),
                                                   ImGui::ColorConvertFloat4ToU32(Color));
}

void DrawESPLine(ImVec2 center, ImVec2 headPos, ImU32 color, float thickness = 1.5f) {
    ImDrawList* draw_list = ImGui::GetForegroundDrawList();
    draw_list->AddLine(center, headPos, color, thickness);
}

// FIX: Enemy counter with curved black layout but no border
void DrawEnemyCounter() {
    auto* draw = ImGui::GetForegroundDrawList();
    std::string s = std::to_string(PlayerCount);

    float fontSz = 28.0f; // Diperbesar sesuai request
    ImVec2 textSize = ImGui::GetFont()->CalcTextSizeA(fontSz, FLT_MAX, 0.0f, s.c_str());
    float centerX = abs_ScreenX / 2.0f;
    float topY    = 40.0f;
    
    // Background kecil sekadar untuk teks
    draw->AddRectFilled(
        ImVec2(centerX - textSize.x/2 - 10, topY - 4),
        ImVec2(centerX + textSize.x/2 + 10, topY + textSize.y + 4),
        IM_COL32(0, 0, 0, 150),
        4.0f
    );

    // Teks (Merah kalau ada musuh, Putih kalau 0)
    ImU32 color = (PlayerCount > 0) ? IM_COL32(255, 50, 50, 255) : IM_COL32(255, 255, 255, 255);
    
    draw->AddText(
        nullptr,
        fontSz,
        ImVec2(centerX - textSize.x * 0.5f, topY),
        color,
        s.c_str()
    );
}



void DrawHealthBar(float x, float y, float width, float height, float health, bool isBot) {
    ImDrawList* draw_list = ImGui::GetForegroundDrawList();
    
    
    draw_list->AddRectFilled(ImVec2(x, y), ImVec2(x + width, y + height), ImColor(0, 0, 0, 150), 0.0f);
    
    float healthHeight = (height - 1) * (health / 100.0f); // Subtract 1 pixel to avoid overflow
    ImColor healthColor = ImColor(0, 255, 0, 220); // Green color
    
 
    float healthStartY = y + (height - healthHeight);
    
    // Draw health fill - ensures same height as ESP box
    draw_list->AddRectFilled(ImVec2(x, healthStartY), 
                           ImVec2(x + width, y + height - 1), // Subtract 1 to avoid overflow
                           healthColor, 0.0f);
}

void DrawInfoBox(float x, float y, float width, float height, const char* distanceText, const char* nameText) {
    ImDrawList* draw_list = ImGui::GetForegroundDrawList();
    
    // Black background - no curve, no border
    draw_list->AddRectFilled(ImVec2(x, y), ImVec2(x + width, y + height), ImColor(0, 0, 0, 180), 0.0f);
    
    // FIX: Draw distance first, then name with some spacing
    ImVec2 distanceSize = ImGui::CalcTextSize(distanceText);
    ImVec2 nameSize = ImGui::CalcTextSize(nameText);
    
    // Distance text (top)
    ImVec2 distancePos = ImVec2(x + (width - distanceSize.x) / 2, y + 5);
    draw_list->AddText(distancePos, ImColor(255, 255, 0, 255), distanceText);
    
    // Name text (bottom with spacing)
    ImVec2 namePos = ImVec2(x + (width - nameSize.x) / 2, y + height - nameSize.y - 5);
    draw_list->AddText(namePos, ImColor(255, 255, 0, 255), nameText);
}



// NEW: Main ESP Box function that ensures same height for box and health bar
void DrawESPBoxWithHealth(float boxX, float boxY, float boxWidth, float boxHeight, float health, const char* distanceText, const char* nameText, bool isBot) {
    ImDrawList* draw_list = ImGui::GetForegroundDrawList();
    
    // ESP Box (white border)
    draw_list->AddRect(ImVec2(boxX, boxY), ImVec2(boxX + boxWidth, boxY + boxHeight), 
                      ImColor(255, 255, 255, 255), 0.0f, 0, 2.0f);
    
    // Health bar position (right side of ESP box with same height)
    float healthBarWidth = 8.0f; // Width of health bar
    float healthBarX = boxX + boxWidth + 3.0f; // Small gap from ESP box
    float healthBarY = boxY; // SAME Y position as ESP box
    float healthBarHeight = boxHeight; // EXACT SAME HEIGHT as ESP box
    
    // Draw health bar with same height
    DrawHealthBar(healthBarX, healthBarY, healthBarWidth, healthBarHeight, health, isBot);
    
    // Info box position (above ESP box)
    float infoBoxWidth = boxWidth + healthBarWidth + 3.0f; // Width to cover both ESP box and health bar
    float infoBoxHeight = 35.0f; // Fixed height for info box
    float infoBoxX = boxX - 1.0f; // Align with ESP box
    float infoBoxY = boxY - infoBoxHeight - 2.0f; // Above ESP box with small gap
    
    // Draw info box
    DrawInfoBox(infoBoxX, infoBoxY, infoBoxWidth, infoBoxHeight, distanceText, nameText);
}

struct ImVec3 {
    float x, y, z;

    constexpr ImVec3() : x(0.0f), y(0.0f), z(0.0f) {}

    constexpr ImVec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
};

struct Vector4 { float x, y, z, w; };
struct iTransformAccess {
    uintptr_t data;
    int index;
};
struct iTransformData {
    uintptr_t matrices;
    uintptr_t indices;
};

double hs =
180 / 3.1415926535897932385, result, y_result, minhp, x[4], z[4], xr[4], zxjl, ylpd, khpd;
long long kjpdzz, sbxy;
int zdjl = 100;

struct MatrixData {
    Vector4 Position;
    Quaternion Rotation;
    Vector4 Scale;
};

static Vector3 GetPosition(uintptr_t Transform) {
    auto pos = Vector3(0, 0, 0);
    if (Transform == 0) return pos;

    auto transformObjValue = ReadPtr(Transform + Offsets::Transform_Component);
    if (transformObjValue == 0) return pos;

    int rawIndex = Memory::Read<int>(transformObjValue + Offsets::Transform_Index);
    if (rawIndex < 0) return pos;
    
    uintptr_t indexValue = (uintptr_t)rawIndex;
    auto matrixValue = ReadPtr(transformObjValue + Offsets::Transform_Matrix);
    if (matrixValue == 0) return pos;

    auto matrixListValue = ReadPtr(matrixValue + Offsets::Transform_MatrixList);
    auto matrixIndicesValue = ReadPtr(matrixValue + Offsets::Transform_MatrixIndices);

    auto resultValue = Memory::Read<Vector3>(matrixListValue + (indexValue * 0x30));

    int maxTries = 50;
    int tries = 0;
    int transformIndex = Memory::Read<int>(matrixIndicesValue + (indexValue * 4));

    while (transformIndex >= 0 && tries < maxTries) {
        tries++;
        uintptr_t tIndex64 = (uintptr_t)transformIndex;
        auto tMatrixValue = Memory::Read<MatrixData>(matrixListValue + (tIndex64 * 0x30));

        auto rotX = tMatrixValue.Rotation.x;
        auto rotY = tMatrixValue.Rotation.y;
        auto rotZ = tMatrixValue.Rotation.z;
        auto rotW = tMatrixValue.Rotation.w;

        auto scaleX = resultValue.x * tMatrixValue.Scale.x;
        auto scaleY = resultValue.y * tMatrixValue.Scale.y;
        auto scaleZ = resultValue.z * tMatrixValue.Scale.z;

        resultValue.x = tMatrixValue.Position.x + scaleX +
                        (scaleX * ((rotY * rotY * -2.0f) - (rotZ * rotZ * 2.0f))) +
                        (scaleY * ((rotW * rotZ * -2.0f) - (rotY * rotX * -2.0f))) +
                        (scaleZ * ((rotZ * rotX * 2.0f) - (rotW * rotY * -2.0f)));
        resultValue.y = tMatrixValue.Position.y + scaleY +
                        (scaleX * ((rotX * rotY * 2.0f) - (rotW * rotZ * -2.0f))) +
                        (scaleY * ((rotZ * rotZ * -2.0f) - (rotX * rotX * 2.0f))) +
                        (scaleZ * ((rotW * rotX * -2.0f) - (rotZ * rotY * -2.0f)));
        resultValue.z = tMatrixValue.Position.z + scaleZ +
                        (scaleX * ((rotW * rotY * -2.0f) - (rotX * rotZ * -2.0f))) +
                        (scaleY * ((rotY * rotZ * 2.0f) - (rotW * rotX * -2.0f))) +
                        (scaleZ * ((rotX * rotX * -2.0f) - (rotY * rotY * 2.0f)));

        transformIndex = Memory::Read<int>(matrixIndicesValue + (tIndex64 * 4));
    }
    if (tries < maxTries) pos = resultValue;
    return pos;
}

static Vector3 GetNodePosition(uintptr_t nodeTransform) {
    if (nodeTransform < 0x1000000) return Vector3(0, 0, 0);
    auto transformValue = ReadPtr(nodeTransform + Offsets::Transform_Component);
    if (transformValue < 0x1000000) return Vector3(0, 0, 0);
    return GetPosition(transformValue);
}

#include "silent_aim.h"
#include "Silent360.h"
#include "AimbotRage.h"


int aimstate = 1;
int grjj = 1;
int grjjj = 1;

Vector3A relEnt,focPos;
int gettt;
long myteams;
long teams;
float xqa,yqa;

bool ignorek,ignoreb;

static bool aimCollider = false;
bool isAim;
bool ammo;
long cc;

bool drawWeaponIcon = false;
struct TextureCache { GLuint id; int w; int h; };
std::map<std::string, TextureCache> loadedWeapons;

bool LoadTextureFromMemory(const unsigned char* image_data, int image_data_size, GLuint* out_texture, int* out_width, int* out_height) {
    int image_width = 0, image_height = 0;
    unsigned char* image_data_decoded = stbi_load_from_memory(image_data, image_data_size, &image_width, &image_height, NULL, 4);
    if (image_data_decoded == NULL) return false;
    GLuint image_texture;
    glGenTextures(1, &image_texture);
    glBindTexture(GL_TEXTURE_2D, image_texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, image_width, image_height, 0, GL_RGBA, GL_UNSIGNED_BYTE, image_data_decoded);
    stbi_image_free(image_data_decoded);
    *out_texture = image_texture;
    *out_width = image_width;
    *out_height = image_height;
    return true;
}

const char* GetWeaponNameFromID(int id) {
    switch (id) {
        case 0: return "AK47";
        case 1: return "Fist";
        case 2: return "M4A1";
        case 3: return "USP";
        case 4: return "AWM";
        case 5: return "M1014";
        case 6: return "AK47";
        case 7: return "UMP";
        case 8: return "MP5";
        case 9: return "DESERT-EAGLE";
        case 10: return "G18";
        case 11: return "M14";
        case 12: return "SCAR";
        case 13: return "VSS";
        case 14: return "GROZA";
        case 15: return "MP40";
        case 16: return "PAN";
        case 17: return "PARANG";
        case 18: return "SKS";
        case 19: return "M249";
        case 20: return "M1873";
        case 21: return "KAR98K";
        case 24: return "FAMAS";
        case 25: return "M500";
        case 26: return "SVD";
        case 27: return "BAT";
        case 28: return "XM8";
        case 29: return "SPAS12";
        case 30: return "M60";
        case 32: return "P90";
        case 33: return "AN94";
        case 34: return "KATANA";
        case 35: return "CG15";
        case 39: return "PLASMA";
        case 41: return "M1887";
        case 43: return "THOMPSON";
        case 45: return "M82B";
        case 46: return "AUG";
        case 47: return "PARAFAL";
        case 48: return "WOODPECKER";
        case 49: return "VECTOR";
        case 50: return "MAG-7";
        case 51: return "SCYTHE";
        case 54: return "KORD";
        case 55: return "M1917";
        case 56: return "USP";
        case 57: return "KINGFISHER";
        case 58: return "UZI";
        case 60: return "MP5";
        case 61: return "M60";
        case 62: return "VSS";
        case 63: return "M14";
        case 64: return "KAR98K";
        case 65: return "AWM";
        case 67: return "FAMAS";
        case 70: return "GROZA";
        case 71: return "M249";
        case 72: return "SVD";
        case 73: return "G36";
        case 74: return "G36";
        case 75: return "M24";
        case 78: return "HEALING-SNIPER";
        case 80: return "M4A1";
        case 81: return "M4A1";
        case 82: return "M4A1";
        case 86: return "CHARGE-BUSTER";
        case 88: return "MAC10";
        case 89: return "AC80";
        case 93: return "HEALING-PISTOL";
        case 99: return "SHIELD-GUN";
        case 100: return "FLAMETHROWER";
        case 119: return "M1887";
        case 120: return "MP5";
        case 121: return "MP5";
        case 122: return "M60";
        case 123: return "M60";
        case 124: return "VSS";
        case 125: return "VSS";
        case 126: return "M14";
        case 127: return "M14";
        case 128: return "KAR98K";
        case 129: return "KAR98K";
        case 130: return "FAMAS";
        case 131: return "FAMAS";
        case 150: return "BIZON";
        case 178: return "SCAR";
        case 179: return "SCAR";
        case 180: return "SCAR";
        case 184: return "M1014";
        case 185: return "M1014";
        case 186: return "M1014";
        case 193: return "AUG";
        case 194: return "AUG";
        case 195: return "AUG";
        case 228: return "MAC10";
        case 229: return "MAC10";
        case 230: return "MAC10";
        case 21001: return "HEALING-PISTOL";
        default: return "";
    }
}

void Rantai()
{

static int selectedItem = 0;

    const char* items[] = { "Item 1", "Item 2", "Item 3" };
    long SSS = 0;
   py = abs_ScreenY / 2;  
   px = abs_ScreenX / 2;
    float top, right, left, bottom, x1, top1;   
    
    
    // FIX: Beautiful enemy counter
    DrawEnemyCounter();
    
    // Aim circle
    if (DrawIo[20]) {       
        ImGui::GetForegroundDrawList()->AddCircle({px, py}, NumIo[3], ImColor(255, 255, 255, 255), 0, 2.5f);     
    }

    if (DrawIo[21]) {	
        ImGui::GetForegroundDrawList()->AddRectFilled({0, 0}, {px * 2, py * 2}, ImColor(0, 0, 0, 110));
        std::string ssf = "Don't drop the control, long press and drag";
        auto textSize = ImGui::CalcTextSize(ssf.c_str());
        ImGui::GetForegroundDrawList()->AddRectFilled(
            {NumIo[6] - NumIo[7] / 2, py * 2 - NumIo[5] + NumIo[7] / 2}, 
            {NumIo[6] + NumIo[7] / 2, py * 2 - NumIo[5] - NumIo[7] / 2}, 
            ImColor(255, 0, 0, 120)); 
        ImGui::GetForegroundDrawList()->AddText(NULL, 32, 
            {NumIo[6] - (textSize.x / 2), py * 2 - NumIo[5]}, 
            ImColor(255, 255, 255), ssf.c_str());                                                   
    }  
    
    

    // ATUALIZADO: Endereços do draw.cpp
    long slot1 = ReadPtr(il2cpp + Offsets::InitBase);
    long GameFacade = slot1;
    // 32-bit: InitBase butuh double-dereference (struktur 32-bit)
    if (Offsets::InitBaseDoubleDeref && slot1 > 0x1000000) {
        long inner = ReadPtr(slot1);
        if (inner > 0x1000000) GameFacade = inner;
    }
    if (GameFacade == 0) {
        static bool logged_once = false;
        if (!logged_once) {
            /* WriteLog("[-] GameFacade bernilai 0! Offset InitBase (0x%lx) mungkin salah atau Game belum masuk ke Lobby/Match.", Offsets::InitBase); */
            logged_once = true;
        }
        usleep(100000); // 100ms
        return; // wait until game is fully loaded
    }
    
    // Only log if it's found (and maybe just once, but logging once requires a static bool. Let's just remove the spammy log)
    // WriteLog("[*] GameFacade: %lx", GameFacade); 

    long staticGameFacade = ReadPtr(GameFacade + Offsets::StaticClass);
    long currentGame = ReadPtr(staticGameFacade + Offsets::BaseGame);
    long currentMatch = ReadPtr(currentGame + Offsets::CurrentMatch);
    long oneself = ReadPtr(currentMatch + Offsets::LocalPlayer); 
	auto entityDictionary = ReadPtr(currentGame + Offsets::DictionaryEntities);
    
    PlayerCount = 0; 
    AimCount = 0;
    AimObjCount = 0;
    ab = 0;
    AimbotDragBeginFrame();
    rageEnemyCount = 0;
    if (silent360Enable && (uintptr_t)oneself > 0x1000000) {
        Silent360::BeginFrame((uintptr_t)oneself);
    }

    // Silent Aim: reset lockedDist tiap frame (bukan hasTarget!)
    // hasTarget TIDAK di-reset di sini agar thread terus tulis aim selama enemy loop jalan
    // Jika ada peluru ditembak selama enemy loop (~1ms), aim tetap mengarah ke posisi frame sebelumnya
    bool silentFoundThisFrame = false; // tracker: apakah target ditemukan frame ini
    if (silentAim && (uintptr_t)oneself > 0x1000000) {
        std::lock_guard<std::mutex> sa_lk(g_silentMtx);
        g_silentLockedEnemy = 0;    // reset untuk re-seleksi target terbaik
        g_silentLockedDist  = 1e9f; // reset dist
        g_silentLocalPlayer = (uintptr_t)oneself;
    }


    if (oneself == 0 || entityDictionary == 0) return;
    
    // FIX: MonoDictionary reading matching EXTERNALKIW behavior safely
    // Layout ABI: 64-bit = 0x18/0x20/0x20/stride 0x18/value 0x10 | 32-bit = 0xC/0x10/0x10/stride 0x10/value 0xC
    uintptr_t dictData = ReadPtr(entityDictionary + Offsets::Dict_Entries);
    if (dictData == 0) return;
    
    int numValues = Memory::Read<int>(entityDictionary + Offsets::Dict_Count); // Count offset mengikuti ABI
    if (numValues <= 0 || numValues > 2000) return; // Prevent garbage loops!
    
    auto valuesPtr = dictData + Offsets::Dict_ArrayData;
    
    // Read Camera Matrix once
    long followCameraActual = ReadPtr(oneself + Offsets::FollowCamera); 
    auto camera = ReadPtr(followCameraActual + Offsets::Camera);
    auto cameraBase = ReadPtr(camera + Offsets::Camera_IntPtr);
    Matrix = cameraBase + Offsets::ViewMatrix;
    memset(matrix, 0, 16 * 4);
    vm_readv(Matrix, matrix, 16 * 4);

    // ── SHURIKEN (INF DAMAGE) ── [DISABLED]
    /*
    {
        uintptr_t localPlayer = (uintptr_t)oneself;
        if (localPlayer > 0x1000000) {
            uintptr_t attributes = Memory::Read<uintptr_t>(localPlayer + Offsets::PlayerAttributes);
            if (attributes > 0x1000000) {
                Memory::Write<float>(attributes + Offsets::BuffDamage,
                    shuriken ? 9014280192.0f : 1.0f);
            }
        }
    }
    */




    for (int x = 0; x < numValues; x++) {
        uintptr_t entryAddr = valuesPtr + (x * Offsets::Dict_EntryStride);
        Objaddr = ReadPtr(entryAddr + Offsets::Dict_EntryValue); // EnemyList
        
        if (Objaddr == 0 || Objaddr < 0x1000000) continue;
        if (Objaddr == oneself) continue;

        // ── UJI SEMUA OFFSET (OLD vs DUMP) — sekali per sesi ──
        if (!g_offsetValidationDone) {
            OffsetVal::RunOffsetValidation((uintptr_t)il2cpp,
                                           (uintptr_t)GameFacade,
                                           (uintptr_t)staticGameFacade,
                                           (uintptr_t)currentGame,
                                           (uintptr_t)currentMatch,
                                           (uintptr_t)oneself,
                                           (uintptr_t)Objaddr);
            g_offsetValidationDone = true;
        }

        // ── FIX TEAM CHECK GANDA: Skip teman sendiri ──
        // Metode 1: TeamID langsung (tercepat)
        {
            long myteamID  = Memory::Read<long>((uintptr_t)oneself + 0x24C);
            long eneTeamID = Memory::Read<long>(Objaddr + 0x24C);
            if (myteamID != 0 && eneTeamID != 0 && myteamID == eneTeamID) continue;
        }
        // Metode 2: Avatar_Data_IsTeam flag (backup)
        {
            uintptr_t avatarMgr = ReadPtr(Objaddr + Offsets::AvatarManager);
            if (avatarMgr > 0x1000000) {
                uintptr_t avatar = ReadPtr(avatarMgr + Offsets::Avatar);
                if (avatar > 0x1000000) {
                    uintptr_t avatarData = ReadPtr(avatar + Offsets::Avatar_Data);
                    if (avatarData > 0x1000000) {
                        bool isTeamMate = Memory::Read<bool>(avatarData + Offsets::Avatar_Data_IsTeam);
                        if (isTeamMate) continue; // skip teman!
                    }
                }
            }
        }

        auto isClientBot = Memory::Read<bool>(Objaddr + Offsets::IsClientBot);
        
        // ─────────────────────────────────────────────────────
        // FILTER DEAD / KNOCKED
        // Layer 1: isDead flag (0xB0)         → mati langsung
        // Layer 2: shadowBase deadStateVal     → 2=mati(skip), 1=knocked(warna merah)
        // TIDAK ada HP chain / avatar check / double-read → penyebab flicker
        // ─────────────────────────────────────────────────────

        // ── FILTER MATI/HIDUP ──
        // Log sudah dianalisa: isDead flag BEKERJA, bone=0 BEKERJA.
        // shadowBase=0x2290 salah untuk versi ini → abaikan XPose/knock state
        
        // Cek dead dari 2 offset (Player_IsDead aktif, 0x7C sebagai backup dari EXTERNALKIW64)
        bool isDead = Memory::Read<bool>(Objaddr + Offsets::Player_IsDead) || Memory::Read<bool>(Objaddr + 0x7C);
        if (isDead) continue;

        // isKnocked: shadowBase tidak valid di versi ini, tampilkan semua sebagai hijau
        bool isKnocked = false;

        // ── Bone pointer harus valid ──
        uintptr_t headBone  = ReadPtr(Objaddr + Offsets::Bone_Head);
        uintptr_t rootBoneR = ReadPtr(Objaddr + Offsets::Bone_RightFoot);
        uintptr_t rootBoneL = ReadPtr(Objaddr + Offsets::Bone_LeftFoot);

        if (!headBone || !rootBoneR || !rootBoneL) continue;
        if (headBone  < 0x1000000 || rootBoneR < 0x1000000 || rootBoneL < 0x1000000) continue;

        // Baca posisi bone
        Vector3 HeadPosV3 = GetNodePosition(headBone);
        Vector3 FeetPosR  = GetNodePosition(rootBoneR);
        Vector3 FeetPosL  = GetNodePosition(rootBoneL);
        Vector3 FeetPosV3 = (FeetPosR.y < FeetPosL.y) ? FeetPosR : FeetPosL;

        // Posisi (0,0,0) = bone tidak aktif / ghost entity — skip
        if (HeadPosV3.x == 0.0f && HeadPosV3.y == 0.0f && HeadPosV3.z == 0.0f) continue;
        if (FeetPosV3.x == 0.0f && FeetPosV3.y == 0.0f && FeetPosV3.z == 0.0f) continue;

        // ── Jarak & ketinggian ──
        Vector3 MyHeadV3 = GetNodePosition(ReadPtr(oneself + Offsets::Bone_Head));
        float heightDiff = HeadPosV3.y - MyHeadV3.y;
        if (heightDiff > 150.0f) continue; // di pesawat = skip

        float Distance = sqrtf(
            (HeadPosV3.x - MyHeadV3.x)*(HeadPosV3.x - MyHeadV3.x) +
            (HeadPosV3.y - MyHeadV3.y)*(HeadPosV3.y - MyHeadV3.y) +
            (HeadPosV3.z - MyHeadV3.z)*(HeadPosV3.z - MyHeadV3.z)

        );

        // ── SILENT 360 (Tembus 360°, musuh di belakang/samping/depan tetap kena) ──
        if (silent360Enable) {
            bool isKnocked360 = Memory::Read<bool>(Objaddr + Offsets::IsKnocked_Flag) || Memory::Read<bool>(Objaddr + 0x7C);
            Vector3 targetBone360 = HeadPosV3;
            if (silent360Mode == 0) {
                // Body: Hip
                uintptr_t hipB = ReadPtr(Objaddr + Offsets::Bone_Hip);
                if (hipB > 0x1000000) {
                    Vector3 bp = GetNodePosition(hipB);
                    if (bp.x != 0.0f || bp.y != 0.0f || bp.z != 0.0f) targetBone360 = bp;
                }
            } else if (silent360Mode == 1) {
                // Legit: Chest -> Spine -> Head (rotasi per 400ms)
                static auto legitTimer360 = std::chrono::steady_clock::now();
                static int  legitPhase360 = 0;
                auto now360 = std::chrono::steady_clock::now();
                long ms360  = std::chrono::duration_cast<std::chrono::milliseconds>(now360 - legitTimer360).count();
                if      (ms360 >= 1200) { legitTimer360 = now360; legitPhase360 = 0; }
                else if (ms360 >= 800)  { legitPhase360 = 2; } // Head
                else if (ms360 >= 400)  { legitPhase360 = 1; } // Spine
                else                    { legitPhase360 = 0; } // Chest
                uintptr_t tB = ReadPtr(Objaddr + Offsets::Bone_Head);
                if      (legitPhase360 == 0) tB = ReadPtr(Objaddr + Offsets::Bone_Chest);
                else if (legitPhase360 == 1) tB = ReadPtr(Objaddr + Offsets::Bone_Spine);
                if (tB > 0x1000000) {
                    Vector3 bp = GetNodePosition(tB);
                    if (bp.x != 0.0f || bp.y != 0.0f || bp.z != 0.0f) targetBone360 = bp;
                }
            } // silent360Mode == 2 -> Head (default targetBone360 = HeadPosV3)

            Silent360::ConsiderEnemy(Objaddr, Distance, targetBone360, isKnocked360, silentIgnoreKnock, silentMaxDist);
        }

        // ── DAFTARKAN KE LIST MUSUH UNTUK AIMBOT RAGE ──
        // HARUS sebelum filter disEsp agar rage bisa lock musuh di luar range ESP tapi dalam maxDist
        if (aimbotRageEnable && rageEnemyCount < 100) {
            rageEnemyList[rageEnemyCount]  = Objaddr;
            rageEnemyDists[rageEnemyCount] = Distance;
            rageEnemyCount++;
        }

        if (Distance > disEsp) continue;





        // =============================================================
        // FORMULA IDENTIK DENGAN REFERENSI Draw64 YANG BEKERJA
        // Referensi membaca posisi sebagai Vector3A dari memory:
        //   struct Vector3A { float X; float Z; float Y; }
        //   (field ke-2 adalah Z, field ke-3 adalah Y)
        // Unity world pos → Vector3A: X=x, Z=y(Up), Y=z(Forward)
        // W2S pakai D.X, D.Z, D.Y (BUKAN D.X, D.Y, D.Z!)
        // =============================================================

        extern float esp_offset_x;
        extern float esp_offset_y;

        // Set px/py per frame (sama seperti referensi)
        px = (float)abs_ScreenX / 2.0f;
        py = (float)abs_ScreenY / 2.0f;

        // Konversi feet position ke Vector3A dengan mapping benar
        // FeetPos.X = bone.x (Right), FeetPos.Z = bone.y (Up), FeetPos.Y = bone.z (Forward)
        Vector3A FeetPos;
        FeetPos.X = FeetPosV3.x;
        FeetPos.Z = FeetPosV3.y; // Unity Y (Up) → Vector3A.Z
        FeetPos.Y = FeetPosV3.z; // Unity Z (Forward) → Vector3A.Y

        // Tambah offset vertical sedikit (seperti referensi: D.Z += 0.5)
        // HAPUS: FeetPos.Z += 0.5f; -> Jangan ditambah agar kaki benar-benar di bawah!

        // W2S: gunakan D.X, D.Z, D.Y sesuai referensi
        float camear_z = matrix[3]*FeetPos.X + matrix[7]*FeetPos.Z + matrix[11]*FeetPos.Y + matrix[15];
        if (camear_z < 0.01f) continue; // di belakang kamera

        // ── BOX: Hitung dari posisi screen nyata ──
        // Langkah 1: project kepala dan kaki ke screen (untuk Y/tinggi box)
        float head_sy_temp;
        Vector3A HeadPos;
        HeadPos.X = HeadPosV3.x;
        HeadPos.Z = HeadPosV3.y;
        HeadPos.Y = HeadPosV3.z;

        float cz = matrix[3]*HeadPos.X + matrix[7]*HeadPos.Z + matrix[11]*HeadPos.Y + matrix[15];
        if (cz > 0.01f) {
            head_sy_temp = py - (matrix[1]*HeadPos.X + matrix[5]*HeadPos.Z + matrix[9]*HeadPos.Y + matrix[13]) / cz * py;
            float head_sx_temp = px + (matrix[0]*HeadPos.X + matrix[4]*HeadPos.Z + matrix[8]*HeadPos.Y + matrix[12]) / cz * px;
            float toe_sy = py - (matrix[1]*FeetPos.X + matrix[5]*FeetPos.Z + matrix[9]*FeetPos.Y + matrix[13]) / camear_z * py;

            float headToFeetHeight = abs(toe_sy - head_sy_temp);

            // ── FIX BOX SIZE: FIXED RATIO (Seperti EXTERNALKIW) ──
            // Diperbesar 2x lipat (secara visual) agar skeleton selalu muat
            float boxHeight = headToFeetHeight * 1.30f; // Lebih tinggi
            float boxWidth  = boxHeight * 0.65f;        // Lebih lebar

            float boxCenterX = head_sx_temp;     // Center patokan dari kepala

            // Naikkan top lebih tinggi sedikit agar kepala tidak kepotong
            top    = head_sy_temp - (headToFeetHeight * 0.15f) + esp_offset_y;
            bottom = top + boxHeight;
            left   = boxCenterX - (boxWidth / 2.0f) + esp_offset_x;
            right  = boxCenterX + (boxWidth / 2.0f) + esp_offset_x;
        } else {
            top = 0; bottom = 0; left = 0; right = 0;
        }

        float middleX = left + (right - left) / 2.0f;

        // Head screen position (untuk DrawLine ke kepala)
        float head_sx, head_sy;
        if (cz > 0.01f) {
            head_sx = px + (matrix[0]*HeadPos.X + matrix[4]*HeadPos.Z + matrix[8]*HeadPos.Y + matrix[12]) / cz * px;
            head_sy = py - (matrix[1]*HeadPos.X + matrix[5]*HeadPos.Z + matrix[9]*HeadPos.Y + matrix[13]) / cz * py;
        } else {
            head_sx = middleX; head_sy = top;
        }


        float height = bottom - top;
        int currentHealth = 200;
        // Chain HP mengikuti ABI: 64-bit = 0x10/0x20/0x18 | 32-bit = 0x8/0x10/0x10
        uintptr_t possibleStartOffsets[] = { 0x90, 0x68, 0x70, 0x88, 0x80 };
        for (int i = 0; i < 5; i++) {
            uintptr_t getCurHp = ReadPtr(Objaddr + possibleStartOffsets[i]);
            if (getCurHp > 0x10000) {
                uintptr_t getCur = ReadPtr(getCurHp + Offsets::PlayerData_PoolObj);
                if (getCur > 0x10000) {
                    uintptr_t hpPtr = ReadPtr(getCur + Offsets::PlayerData_Pool);
                    if (hpPtr > 0x10000) {
                        short h = Memory::Read<short>(hpPtr + Offsets::Pool_Health);
                        if (h > 0 && h <= 250) {
                            currentHealth = h;
                            break;
                        }
                    }
                }
            }
        }
        
        // IsKnock? (hanya untuk referensi, tidak digunakan filter)
        // long get_dead = ReadPtr(ReadPtr(Objaddr + 0x18d0)+0x18); 
        // long isKnock = Memory::Read<int>(get_dead+0x10);

        // (Distance & MyHeadV3 sudah dihitung di atas sebelum W2S)

        // ══════════════════════════════════════════════════════════════
        // FIX NAMA PLAYER — baca dari IL2CPP String dengan validasi ketat
        // IL2CPP String layout (ABI):
        //   64-bit: m_length [0x10], chars [0x14] | 32-bit: m_length [0x8], chars [0xC]
        // Offset nama: Offsets::Player_Name & fallback 0x4A0 (original 64-bit)
        // ══════════════════════════════════════════════════════════════
        {
            bool nameRead = false;
            uintptr_t namePtrs[] = { Offsets::Player_Name, 0x4A0 };

            for (int ni = 0; ni < 2 && !nameRead; ni++) {
                uintptr_t NameAddr = ReadPtr(Objaddr + namePtrs[ni]);
                // PENTING: harus > 0x1000000, bukan > 0x1000! Cek lama terlalu lemah
                if (NameAddr < 0x1000000) continue;

                int nameLen = Memory::Read<int>(NameAddr + Offsets::Il2CppString_Length);
                if (nameLen <= 0 || nameLen > 64) continue;

                uint16_t utf16Buf[65] = {0};
                vm_readv(NameAddr + Offsets::Il2CppString_Chars, utf16Buf, (size_t)(nameLen * 2));

                int outIdx = 0;
                bool hasValidChar = false;
                for (int ci = 0; ci < nameLen && outIdx < 98; ci++) {
                    uint16_t ch = utf16Buf[ci];
                    if (ch == 0) break;
                    // Filter karakter kontrol/sampah
                    if (ch < 0x20 && ch != 0) continue;

                    hasValidChar = true;
                    if (ch < 0x80) {
                        PlayerName[outIdx++] = (char)ch;
                    } else if (ch < 0x800) {
                        if (outIdx + 1 >= 98) break;
                        PlayerName[outIdx++] = (char)(0xC0 | (ch >> 6));
                        PlayerName[outIdx++] = (char)(0x80 | (ch & 0x3F));
                    } else {
                        if (outIdx + 2 >= 98) break;
                        PlayerName[outIdx++] = (char)(0xE0 | (ch >> 12));
                        PlayerName[outIdx++] = (char)(0x80 | ((ch >> 6) & 0x3F));
                        PlayerName[outIdx++] = (char)(0x80 | (ch & 0x3F));
                    }
                }
                PlayerName[outIdx] = '\0';

                if (hasValidChar && outIdx > 0) {
                    nameRead = true; // berhasil baca nama
                }
            }

            // Fallback: gunakan "Enemy" hanya jika kedua offset gagal
            if (!nameRead || strlen(PlayerName) == 0) {
                strcpy(PlayerName, "Enemy");
            }
        }


        // AIMBOT Logic - gunakan HeadPosV3 (raw bone) bukan Vector3A yang sudah diremap
        if (isAim && Distance <= disAim) {
            float dx = HeadPosV3.x - MyHeadV3.x;
            float dy = HeadPosV3.y - MyHeadV3.y; // y = Up axis
            float dz = HeadPosV3.z - MyHeadV3.z;
            float yaw = atan2(dx, dz) * 57.2958f;
            float pitch = -atan2(dy, sqrt(dx*dx + dz*dz)) * 57.2958f;
            Memory::Write<float>(oneself + 0x4D4, pitch);
            Memory::Write<float>(oneself + 0x4D8, yaw);
            Memory::Write<float>(oneself + 0x4DC, 0.0f);
        }

        // NOTE: Aimbot collider sekarang dihandle oleh AimbotDragUpdate() di akhir loop
        //       menggunakan offset FFMax: AimVisible=0x740, LockedAimingCollider=0x98

        // ── SCREEN BOUNDS CHECK KETAT ──
        // Hanya proses ESP yang benar-benar ada di dalam layar
        // Toleransi sedikit di luar (100px) agar ESP di pinggir tidak krop
        float screenMargin = 100.0f;
        bool onScreen = (top > -screenMargin && bottom < (float)abs_ScreenY + screenMargin &&
                         left > -screenMargin && right < (float)abs_ScreenX + screenMargin);
        if (!onScreen) continue;

        // ── FIX BOX SIZE ──
        // Jika height tidak masuk akal (< 5px atau > seluruh layar), skip
        if (height < 5.0f || height > (float)abs_ScreenY * 1.2f) continue;

        // ── AIMBOT DRAG: Daftarkan enemy valid ke list drag ──
        // Aimbot drag: kirim koordinat relatif ke center layar
        float adDx = head_sx - (float)abs_ScreenX / 2.0f;
        float adDy = head_sy - (float)abs_ScreenY / 2.0f;
        AimbotDragAddEnemy(Objaddr, Distance, adDx, adDy);

        // ── SILENT AIM: Pilih target terbaik ──
        // FIX: Logika ORIGINAL — selalu pilih enemy paling dekat ke crosshair
        if (silentAim) {
            float sa_cx = (float)abs_ScreenX / 2.0f;
            float sa_cy = (float)abs_ScreenY / 2.0f;
            if (SAIsInsideFOV(head_sx, head_sy, sa_cx, sa_cy, silentFov) && Distance <= silentMaxDist) {
                float dx = head_sx - sa_cx, dy = head_sy - sa_cy;
                float screenDist = sqrtf(dx*dx + dy*dy);
                // Original: pick enemy paling dekat ke tengah layar
                if (screenDist < g_silentLockedDist || g_silentLockedEnemy == 0) {

                    // Pilih bone target:
                    // 0=Body : Hip
                    // 1=Legit: Chest/Spine/Head bergantian SETIAP 400ms (bukan tiap frame!)
                    // 2=Head : Head
                    uintptr_t targetBone = ReadPtr(Objaddr + Offsets::Bone_Head);
                    if (silentMode == 0) {
                        targetBone = ReadPtr(Objaddr + Offsets::Bone_Hip);
                    } else if (silentMode == 1) {
                        // Rotasi bone per 400ms: Chest→Spine→Head (siklus 1200ms)
                        // Semua peluru TETAP HIT, hanya zona bervariasi natural
                        static auto legitTimer = std::chrono::steady_clock::now();
                        static int  legitPhase = 0;
                        auto nowL = std::chrono::steady_clock::now();
                        long msL  = std::chrono::duration_cast<std::chrono::milliseconds>(nowL - legitTimer).count();
                        if      (msL >= 1200) { legitTimer = nowL; legitPhase = 0; }
                        else if (msL >= 800)  { legitPhase = 2; } // Head
                        else if (msL >= 400)  { legitPhase = 1; } // Spine (area leher)
                        else                   { legitPhase = 0; } // Chest
                        if      (legitPhase == 0) targetBone = ReadPtr(Objaddr + Offsets::Bone_Chest);
                        else if (legitPhase == 1) targetBone = ReadPtr(Objaddr + Offsets::Bone_Spine);
                        else                      targetBone = ReadPtr(Objaddr + Offsets::Bone_Head);
                    }

                    if (targetBone && targetBone > 0x1000000) {
                        Vector3 bonePos = GetNodePosition(targetBone);
                        if (!(bonePos.x == 0.0f && bonePos.y == 0.0f && bonePos.z == 0.0f)) {
                            std::lock_guard<std::mutex> sa_lk(g_silentMtx);
                            g_silentLockedEnemy = Objaddr;
                            g_silentLockedDist  = screenDist;
                            g_silentTX          = bonePos.x;
                            g_silentTY          = bonePos.y;
                            g_silentTZ          = bonePos.z;
                            g_silentHasTarget   = true;
                            silentFoundThisFrame = true;
                        }
                    }
                }
            }
        }

        // (rageEnemyList sudah diisi sebelum filter disEsp di atas)

        // ── FIX: Isi Aim[] hanya jika SUDAH lulus semua filter ──
        if (ab < 100) {
            Aim[ab].ObjAim = HeadPosV3;
            float scrCenterX = (float)abs_ScreenX / 2.0f;
            float scrCenterY = (float)abs_ScreenY / 2.0f;
            Aim[ab].ScreenDistance = sqrt(pow(head_sx - scrCenterX, 2) + pow(head_sy - scrCenterY, 2));
            Aim[ab].WodDistance = Distance;
            AimCount++;
            ab++;
        }

        // Hitung HANYA enemy yang benar-benar valid & terlihat
        PlayerCount++;
        MaxPlayerCount = AimCount;

        // FIX: Beautiful ESP rendering with all requested changes
        if(height > 0) {
            // ── ESP COLOR: 10 pilihan warna berdasarkan espColorIndex ──
            static const ImU32 espPalette[10] = {
                IM_COL32(255, 255, 255, 255), // 0 Putih
                IM_COL32(220, 30,  30,  255), // 1 Merah
                IM_COL32(50,  230, 50,  255), // 2 Hijau (default)
                IM_COL32(50,  120, 255, 255), // 3 Biru
                IM_COL32(255, 230, 30,  255), // 4 Kuning
                IM_COL32(30,  230, 230, 255), // 5 Cyan
                IM_COL32(255, 140, 30,  255), // 6 Orange
                IM_COL32(255, 80,  180, 255), // 7 Pink
                IM_COL32(160, 60,  255, 255), // 8 Ungu
                IM_COL32(255, 200, 50,  255), // 9 Emas
            };
            int ci = espColorIndex;
            if (ci < 0) ci = 0;
            if (ci > 9) ci = 9;
            ImU32 espCol     = espPalette[ci];
            ImU32 espColFade = (espCol & 0x00FFFFFF) | 0xC8000000; // sedikit transparan
            
            if (drawBox) {
                // Main box pakai espColor
                float r = ((espCol >> 0)  & 0xFF) / 255.0f;
                float g = ((espCol >> 8)  & 0xFF) / 255.0f;
                float b = ((espCol >> 16) & 0xFF) / 255.0f;
                DrawRect(left, top, right - left, bottom - top, ImVec4(r, g, b, 1.0f), 2.0f);
            }

            // ── ESP SKELETON — REAL BONES, Struktur EXTERNALKIW Server.cpp ──
            if (drawSkeleton) {
                ImDrawList* skDraw = ImGui::GetForegroundDrawList();
                ImU32 skLineColor = IM_COL32(255, 0, 0, 220);
                ImU32 skDotColor  = IM_COL32(255, 255, 255, 255);
                float skThick     = 1.5f;
                float height_sk   = (bottom - top);
                float dotRadius   = height_sk * 0.012f;
                if (dotRadius < 0.8f) dotRadius = 0.8f;
                if (dotRadius > 3.0f) dotRadius = 3.0f;

                // W2S helper — identik dengan rumus ESP box
                auto BoneW2S = [&](uintptr_t boneOffset) -> ImVec2 {
                    uintptr_t ptr = ReadPtr(Objaddr + boneOffset);
                    if (ptr < 0x1000000) return ImVec2(-9999, -9999);
                    Vector3 p = GetNodePosition(ptr);
                    if (p.x == 0 && p.y == 0 && p.z == 0) return ImVec2(-9999, -9999);
                    float bX = p.x, bZ = p.y, bY = p.z;
                    float depth = matrix[3]*bX + matrix[7]*bZ + matrix[11]*bY + matrix[15];
                    if (depth < 0.01f) return ImVec2(-9999, -9999);
                    float sx = px + (matrix[0]*bX + matrix[4]*bZ + matrix[8]*bY + matrix[12]) / depth * px;
                    float sy = py - (matrix[1]*bX + matrix[5]*bZ + matrix[9]*bY + matrix[13]) / depth * py;
                    // Tolak jika bone proyeksi JAUH di luar area karakter (1.5× box size margin)
                    float bw = (right - left) * 1.5f;
                    float bh = (bottom - top) * 1.5f;
                    if (sx < left - bw || sx > right + bw || sy < top - bh || sy > bottom + bh)
                        return ImVec2(-9999, -9999);
                    return ImVec2(sx, sy);
                };

                // Sentinel: -9999 = invalid (bukan > 0 karena bone bisa di sisi kiri layar)
                auto valid = [](const ImVec2& v) { return v.x > -9000.f; };

                auto Line = [&](uintptr_t a, uintptr_t b) {
                    ImVec2 sa = BoneW2S(a), sb = BoneW2S(b);
                    if (valid(sa) && valid(sb))
                        skDraw->AddLine(sa, sb, skLineColor, skThick);
                };

                auto Dot = [&](uintptr_t bone) {
                    ImVec2 s = BoneW2S(bone);
                    if (valid(s))
                        skDraw->AddCircleFilled(s, dotRadius, skDotColor);
                };

                // ── GARIS — Anatomi Lurus (Tidak Menyilang) ──
                // Badan
                Line(Offsets::Bone_Spine, Offsets::Bone_Head);
                Line(Offsets::Bone_Spine, Offsets::Bone_Hip);

                // Lengan Kiri
                Line(Offsets::Bone_Spine, Offsets::Bone_LeftShoulder);
                Line(Offsets::Bone_LeftShoulder, Offsets::Bone_LeftElbow);
                Line(Offsets::Bone_LeftElbow, Offsets::Bone_LeftWristJoint);

                // Lengan Kanan
                Line(Offsets::Bone_Spine, Offsets::Bone_RightShoulder);
                Line(Offsets::Bone_RightShoulder, Offsets::Bone_RightElbow);
                Line(Offsets::Bone_RightElbow, Offsets::Bone_RightWristJoint);

                // Kaki Kiri (langsung ke tapak / versi EXTERNALKIW)
                Line(Offsets::Bone_Hip, Offsets::Bone_LeftFoot);

                // Kaki Kanan (langsung ke tapak / versi EXTERNALKIW)
                Line(Offsets::Bone_Hip, Offsets::Bone_RightFoot);

                // ── DOT ──
                Dot(Offsets::Bone_Head);
                Dot(Offsets::Bone_Spine);
                Dot(Offsets::Bone_Hip);
                Dot(Offsets::Bone_LeftShoulder);
                Dot(Offsets::Bone_RightShoulder);
                Dot(Offsets::Bone_LeftElbow);
                Dot(Offsets::Bone_RightElbow);
                Dot(Offsets::Bone_LeftWristJoint);
                Dot(Offsets::Bone_RightWristJoint);
                Dot(Offsets::Bone_LeftFoot);
                Dot(Offsets::Bone_RightFoot);
            }

            // ── ESP WEAPON ICON (BLOCKED PER REQUEST) ──
            /*
            if (drawWeaponIcon) { ... }
            */

            // ── ESP NAME, DISTANCE, HEALTH BAR (Style seperti foto referensi) ──
            {
                ImDrawList* draw = ImGui::GetForegroundDrawList();
                float boxW  = right - left;
                float boxH  = bottom - top;
                float fontSz = 17.0f; // Diperbesar lagi sesuai request

                // ── (1) ESP NAME — di atas box, tengah, pakai espColor ──
                if (DrawIo[3]) {
                    std::string nameText = PlayerName;
                    ImVec2 nameSize = ImGui::GetFont()->CalcTextSizeA(fontSz, FLT_MAX, 0.0f, nameText.c_str());
                    float nameX = left + (boxW - nameSize.x) / 2.0f;
                    float nameY = top - nameSize.y - 4.0f;
                    // Black stroke (4 arah) untuk keterbacaan
                    ImU32 strokeCol = IM_COL32(0, 0, 0, 220);
                    draw->AddText(ImGui::GetFont(), fontSz, ImVec2(nameX-1, nameY),   strokeCol, nameText.c_str());
                    draw->AddText(ImGui::GetFont(), fontSz, ImVec2(nameX+1, nameY),   strokeCol, nameText.c_str());
                    draw->AddText(ImGui::GetFont(), fontSz, ImVec2(nameX,   nameY-1), strokeCol, nameText.c_str());
                    draw->AddText(ImGui::GetFont(), fontSz, ImVec2(nameX,   nameY+1), strokeCol, nameText.c_str());
                    // Warna sesuai espColor
                    draw->AddText(ImGui::GetFont(), fontSz, ImVec2(nameX, nameY), espCol, nameText.c_str());
                }

                // ── (2) HEALTH BAR — bar vertikal di kiri box ──
                if (drawHealth) {
                    float healthPerc = currentHealth / 100.0f;
                    if (healthPerc < 0.0f) healthPerc = 0.0f;
                    if (healthPerc > 1.0f) healthPerc = 1.0f;

                    ImU32 hpColor =
                        (healthPerc > 0.5f)  ? IM_COL32(0, 255, 0, 255)   :
                        (healthPerc > 0.25f) ? IM_COL32(255, 200, 0, 255) :
                                               IM_COL32(255, 40,  0, 255);

                    float barW  = 4.0f;
                    float barX  = left - barW - 3.0f;
                    float barTop    = top;
                    float barBottom = bottom;
                    float filledTop = bottom - boxH * healthPerc;

                    draw->AddRectFilled(ImVec2(barX, barTop), ImVec2(barX + barW, barBottom), IM_COL32(0, 0, 0, 160));
                    draw->AddRectFilled(ImVec2(barX, filledTop), ImVec2(barX + barW, barBottom), hpColor);
                }

                // ── (3) DISTANCE — di bawah box, tengah, pakai espColor + black stroke ──
                if (drawDistance) {
                    char distBuf[32];
                    snprintf(distBuf, sizeof(distBuf), "%.0fm", Distance);
                    ImVec2 distSize = ImGui::GetFont()->CalcTextSizeA(fontSz, FLT_MAX, 0.0f, distBuf);
                    float distX = left + (boxW - distSize.x) / 2.0f;
                    float distY = bottom + 3.0f;
                    // Black stroke (4 arah)
                    ImU32 strokeCol = IM_COL32(0, 0, 0, 220);
                    draw->AddText(ImGui::GetFont(), fontSz, ImVec2(distX-1, distY),   strokeCol, distBuf);
                    draw->AddText(ImGui::GetFont(), fontSz, ImVec2(distX+1, distY),   strokeCol, distBuf);
                    draw->AddText(ImGui::GetFont(), fontSz, ImVec2(distX,   distY-1), strokeCol, distBuf);
                    draw->AddText(ImGui::GetFont(), fontSz, ImVec2(distX,   distY+1), strokeCol, distBuf);
                    // Warna sesuai espColor
                    draw->AddText(ImGui::GetFont(), fontSz, ImVec2(distX, distY), espCol, distBuf);
                }
            }

            if (drawLine) {
                // Line pakai espColor
                ImGui::GetForegroundDrawList()->AddLine(
                    ImVec2((float)px, 80.0f),
                    ImVec2((float)middleX, (float)top),
                    espColFade, 2.0f);
            }
        }
    } // End of ESP for loop


    // Setelah enemy loop: jika tidak ada target ditemukan frame ini -> clear hasTarget
    // INI satu-satunya tempat hasTarget di-set false (bukan di awal frame)
    if (silentAim && !silentFoundThisFrame) {
        std::lock_guard<std::mutex> sa_lk(g_silentMtx);
        g_silentHasTarget = false;
    }
    // Silent Aim: Thread Management
    if (silentAim && (uintptr_t)oneself > 0x1000000) {
        if (!g_silentKeepRunning) {
            g_silentKeepRunning = true;
            if (g_silentThread.joinable()) g_silentThread.join();
            g_silentThread = std::thread(SilentAimThread);
        }
    } else if (!silentAim) {
        SilentAimStop();
    }

    // ── AIMBOT LEGIT / DRAG: Eksekusi Drag ke Kepala ──
    AimbotDragUpdate(aimbotDrag, silentIgnoreKnock);

    // ── SILENT 360: Thread Management ──
    Silent360::UpdateRunning(silent360Enable, (uintptr_t)oneself);

    // ── AIMBOT RAGE: sAim4 Redirect + AimRotation + Collider Lock ──
    UpdateRage(
        aimbotRageEnable,
        silentIgnoreKnock,
        silentFov,
        silentMaxDist,
        matrix,
        (float)abs_ScreenX,
        (float)abs_ScreenY,
        rageEnemyList,
        rageEnemyDists,
        rageEnemyCount,
        (uintptr_t)oneself,
        aimbotRageSmooth,
        (uintptr_t)followCameraActual
    );

    // ── FOV CIRCLE ──
    // SATU FOV Circle untuk semua mode (Silent Aim, Aimbot Drag, Aimbot Rage)
    if (showFovCircle && (silentAim || aimbotDrag || aimbotRageEnable)) {
        float fcx = (float)abs_ScreenX / 2.0f;
        float fcy = (float)abs_ScreenY / 2.0f;
        ImGui::GetForegroundDrawList()->AddCircle(
            ImVec2(fcx, fcy), silentFov,
            IM_COL32(255, 255, 0, 180),
            64, 1.5f
        );
    }


    // ── GAME TIMER — pojok layar ──
    {
        auto now     = std::chrono::steady_clock::now();
        long elapsed = std::chrono::duration_cast<std::chrono::seconds>(now - timerStart).count();
        int  mm      = (int)(elapsed / 60);
        int  ss      = (int)(elapsed % 60);
        char timeBuf[32];
        snprintf(timeBuf, sizeof(timeBuf), "  %02d:%02d  ", mm, ss);

        ImFont*  fnt     = ImGui::GetFont();
        float    fntSz   = 22.0f;
        ImVec2   txtSize = fnt->CalcTextSizeA(fntSz, FLT_MAX, 0.0f, timeBuf);
        float    padX    = 10.0f, padY = 6.0f;
        float    boxW    = txtSize.x + padX * 2.0f;
        float    boxH    = txtSize.y + padY * 2.0f;
        float    margin  = 18.0f;
        float    sw      = (float)abs_ScreenX;
        float    sh      = (float)abs_ScreenY;

        float bx = 0.0f, by = 0.0f;
        switch (timerCorner) {
            case 0: bx = margin;            by = margin;            break; // Top-Left
            case 1: bx = sw - boxW - margin; by = margin;           break; // Top-Right
            case 2: bx = margin;            by = sh - boxH - margin; break; // Bottom-Left
            case 3: bx = sw - boxW - margin; by = sh - boxH - margin; break; // Bottom-Right
            default: bx = sw - boxW - margin; by = margin; break;
        }

        ImDrawList* fdl = ImGui::GetForegroundDrawList();
        // BG gelap
        fdl->AddRectFilled(
            ImVec2(bx, by), ImVec2(bx + boxW, by + boxH),
            IM_COL32(10, 10, 10, 200), 6.0f);
        // Stroke putih tipis
        fdl->AddRect(
            ImVec2(bx, by), ImVec2(bx + boxW, by + boxH),
            IM_COL32(255, 255, 255, 180), 6.0f, 0, 1.2f);
        // Teks putih
        fdl->AddText(fnt, fntSz,
            ImVec2(bx + padX, by + padY),
            IM_COL32(255, 255, 255, 255), timeBuf);
    }

} // End of Rantai()


float esp_offset_x = 0.0f;
float esp_offset_y = 0.0f;
int g_ActiveTouches = 0; // Jumlah jari aktif di layar (3-finger tap detection)

static bool g_menuVisible = true;
static float g_menuAnim   = 1.0f;
static int   g_appState   = 0;     // 0=Halaman Awal, 1=Loading, 2=Main Menu
static float g_loadingProgress = 0.0f;

void RenderMenu() {

    // ── DETEKSI 3 JARI 2x (DOUBLE TAP TOGGLE) ──
    uint64_t now = (uint64_t)(ImGui::GetTime() * 1000);
    static int      tapCount      = 0;
    static uint64_t lastTapTime   = 0;
    static bool     was3Fingers   = false;
    bool is3Fingers = (g_ActiveTouches >= 3);
    if (is3Fingers && !was3Fingers) {
        if (now - lastTapTime < 400) { tapCount++; }
        else                         { tapCount = 1; }
        lastTapTime = now;
        if (tapCount >= 2) { g_menuVisible = !g_menuVisible; tapCount = 0; }
    }
    was3Fingers = is3Fingers;

    // ── ANIMASI ZYGISK STYLE (Scale + Alpha) ──
    float dt = ImGui::GetIO().DeltaTime;
    if (g_menuVisible) { g_menuAnim += dt * 6.0f; if (g_menuAnim > 1.0f) g_menuAnim = 1.0f; }
    else               { g_menuAnim -= dt * 6.0f; if (g_menuAnim < 0.0f) g_menuAnim = 0.0f; }
    if (g_menuAnim < 0.01f) return;

    ImGuiIO& io = ImGui::GetIO();
    io.MouseDrawCursor = false;

    // ── Style push ──
    ImGui::PushStyleVar(ImGuiStyleVar_Alpha,             g_menuAnim);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding,     ImVec2(0, 0));
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing,       ImVec2(0, 0));
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding,      ImVec2(4, 4));
    ImGui::PushStyleVar(ImGuiStyleVar_ScrollbarSize,     20.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding,    6.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding,     3.0f);

    ImGui::PushStyleColor(ImGuiCol_WindowBg,             ImVec4(0.04f, 0.04f, 0.04f, 0.97f));
    ImGui::PushStyleColor(ImGuiCol_TitleBg,              ImVec4(0.04f, 0.04f, 0.04f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_TitleBgActive,        ImVec4(0.04f, 0.04f, 0.04f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarBg,          ImVec4(0.10f, 0.10f, 0.10f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrab,        ImVec4(0.75f, 0.0f, 0.0f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrabHovered, ImVec4(1.0f, 0.15f, 0.15f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrabActive,  ImVec4(1.0f, 0.0f, 0.0f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_Header,               ImVec4(0.15f, 0.15f, 0.15f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_HeaderHovered,        ImVec4(0.2f, 0.2f, 0.2f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_CheckMark,            ImVec4(0.9f, 0.0f, 0.0f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_FrameBg,              ImVec4(0.10f, 0.10f, 0.10f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_FrameBgHovered,       ImVec4(0.18f, 0.18f, 0.18f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_SliderGrab,           ImVec4(0.85f, 0.0f, 0.0f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_SliderGrabActive,     ImVec4(1.0f, 0.2f, 0.2f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_Button,               ImVec4(0.14f, 0.14f, 0.14f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered,        ImVec4(0.22f, 0.22f, 0.22f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_Separator,            ImVec4(0.20f, 0.20f, 0.20f, 1.0f));

    constexpr ImGuiWindowFlags kFlags =
        ImGuiWindowFlags_NoCollapse |
        ImGuiWindowFlags_NoResize   |
        ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoMove;

    // Scale animasi Zygisk
    float scale = 0.8f + 0.2f * g_menuAnim;
    ImGui::SetNextWindowSize(ImVec2(850 * scale, (float)abs_ScreenY * 0.58f * scale), ImGuiCond_Always);
    ImGui::SetNextWindowPos(ImVec2((float)abs_ScreenX * 0.5f, (float)abs_ScreenY * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    ImGui::Begin(O("##KiWMain"), nullptr, kFlags);

    ImDrawList* dl      = ImGui::GetWindowDrawList();
    ImVec2      winPos  = ImGui::GetWindowPos();
    ImVec2      winSize = ImGui::GetWindowSize();

    // ── White stroke border ──
    ImGui::GetForegroundDrawList()->AddRect(
        ImVec2(winPos.x, winPos.y),
        ImVec2(winPos.x + winSize.x, winPos.y + winSize.y),
        IM_COL32(255, 255, 255, (int)(255 * g_menuAnim)), 6.0f, 0, 4.0f);

    // ── Red accent bar kanan ──
    dl->AddRectFilled(
        ImVec2(winPos.x + winSize.x - 9, winPos.y + 8),
        ImVec2(winPos.x + winSize.x - 2, winPos.y + winSize.y - 8),
        IM_COL32(210, 0, 0, (int)(255 * g_menuAnim)), 4.0f);

    // ── Header STICKY ──
    {
        // Background strip merah tipis di belakang header
        dl->AddRectFilled(
            ImVec2(winPos.x, winPos.y),
            ImVec2(winPos.x + winSize.x, winPos.y + 52),
            IM_COL32(12, 12, 12, 255));
        dl->AddLine(
            ImVec2(winPos.x, winPos.y + 52),
            ImVec2(winPos.x + winSize.x, winPos.y + 52),
            IM_COL32(200, 0, 0, 220), 2.0f);

        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0, 0));
        ImGui::Dummy(ImVec2(0, 10));
        const char* headerTxt = O("BYTE FORCE  ||  KERNEL ENGINE");
        float hw = ImGui::CalcTextSize(headerTxt).x;
        ImGui::SetCursorPosX((winSize.x - hw) / 2.0f);
        ImGui::TextColored(ImVec4(1.0f, 1.0f, 1.0f, 1.0f), "%s", headerTxt);
        ImGui::Dummy(ImVec2(0, 10));
        ImGui::PopStyleVar();
    }

    // ── Helper: SectionLabel (putih + teks hitam, seperti foto referensi) ──
    auto SectionLabel = [&](const char* label) {
        ImGui::Dummy(ImVec2(0, 4));
        ImVec2 p = ImGui::GetCursorScreenPos();
        // Sisakan margin kiri 8px, kanan 30px (agar tidak timpa scrollbar)
        float  w = winSize.x - 38.0f;
        float  h = 38.0f;
        // Bg putih seperti foto
        dl->AddRectFilled(ImVec2(p.x + 8, p.y), ImVec2(p.x + 8 + w, p.y + h),
                          IM_COL32(255, 255, 255, 255), 5.0f);
        // Shadow tipis di bawah
        dl->AddRectFilled(ImVec2(p.x + 10, p.y + h), ImVec2(p.x + 8 + w - 2, p.y + h + 3),
                          IM_COL32(0, 0, 0, 60), 0.0f);
        // Teks hitam tebal di tengah
        ImVec2 tsz = ImGui::CalcTextSize(label);
        dl->AddText(ImVec2(p.x + 8 + (w - tsz.x) / 2.0f, p.y + (h - tsz.y) / 2.0f),
                    IM_COL32(10, 10, 10, 255), label);
        ImGui::Dummy(ImVec2(0, h + 6));
    };

    // ── Helper: ItemCheck (label rata kiri, box rata kanan, tidak timpa scrollbar) ──
    auto ItemCheck = [&](const char* label, bool* val) {
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0, 0));
        float  boxSize = 30.0f;
        float  rowH    = 46.0f;
        ImVec2 cp      = ImGui::GetCursorScreenPos();
        // clickW dikurangi 32px agar tidak masuk area scrollbar
        float  clickW  = winSize.x - 32.0f;
        char   btnId[80]; snprintf(btnId, sizeof(btnId), "##icb_%s", label);

        // Hover effect
        bool hovered = ImGui::IsMouseHoveringRect(cp, ImVec2(cp.x + clickW, cp.y + rowH));
        if (hovered)
            dl->AddRectFilled(cp, ImVec2(cp.x + clickW, cp.y + rowH),
                              IM_COL32(255, 255, 255, 8), 0.0f);

        if (ImGui::InvisibleButton(btnId, ImVec2(clickW, rowH))) *val = !(*val);

        // Label teks putih rata kiri
        ImVec2 tsz = ImGui::CalcTextSize(label);
        dl->AddText(ImVec2(cp.x + 18, cp.y + (rowH - tsz.y) / 2.0f),
                    IM_COL32(255, 255, 255, 255), label);

        // Kotak checkbox rata kanan (dalam area clickW, bukan winSize)
        float  bx  = cp.x + clickW - boxSize - 6.0f;
        float  by  = cp.y + (rowH - boxSize) / 2.0f;
        ImVec2 bMin(bx, by), bMax(bx + boxSize, by + boxSize);
        // BG kotak: merah kalau ON, gelap kalau OFF
        dl->AddRectFilled(bMin, bMax,
            *val ? IM_COL32(210, 20, 20, 255) : IM_COL32(25, 25, 25, 255), 7.0f);
        // Border kotak
        dl->AddRect(bMin, bMax,
            *val ? IM_COL32(255, 80, 80, 200) : IM_COL32(120, 120, 120, 150), 7.0f, 0, 1.8f);
        // Centang putih kalau ON
        if (*val) {
            float m = 6.0f;
            dl->AddLine(ImVec2(bx + m,         by + boxSize * 0.55f),
                        ImVec2(bx + boxSize * 0.42f, by + boxSize - m),
                        IM_COL32(255, 255, 255, 255), 3.0f);
            dl->AddLine(ImVec2(bx + boxSize * 0.42f, by + boxSize - m),
                        ImVec2(bx + boxSize - m,     by + m),
                        IM_COL32(255, 255, 255, 255), 3.0f);
        }

        // Divider sangat tipis di bawah baris
        dl->AddLine(ImVec2(cp.x + 14, cp.y + rowH),
                    ImVec2(cp.x + clickW - 14, cp.y + rowH),
                    IM_COL32(255, 255, 255, 14));
        ImGui::PopStyleVar();
    };


    // ── Helper: ItemSlider (Custom Style, text di dalam silinder) ──
    auto ItemSlider = [&](const char* label, float* v, float vmin, float vmax) {
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0, 0));
        float  rowH   = 44.0f;
        ImVec2 cp     = ImGui::GetCursorScreenPos();
        float  clickW = winSize.x - 32.0f;
        
        char btnId[80]; snprintf(btnId, sizeof(btnId), "##sl_%s", label);
        
        // Track bounds
        float  bx = cp.x + 12.0f;
        float  by = cp.y + 4.0f;
        float  bw = clickW - 20.0f;
        float  bh = rowH - 8.0f;
        
        ImGui::InvisibleButton(btnId, ImVec2(clickW, rowH));
        bool active = ImGui::IsItemActive();
        if (active) {
            float mouse_x = ImGui::GetIO().MousePos.x;
            float t = (mouse_x - bx) / bw;
            if (t < 0.0f) t = 0.0f;
            if (t > 1.0f) t = 1.0f;
            *v = vmin + t * (vmax - vmin);
        }

        float t = (*v - vmin) / (vmax - vmin);
        if (t < 0.0f) t = 0.0f;
        if (t > 1.0f) t = 1.0f;

        // BG Bar (Gelap)
        dl->AddRectFilled(ImVec2(bx, by), ImVec2(bx + bw, by + bh),
                          IM_COL32(20, 20, 20, 255), 6.0f);
        // Border Bar
        dl->AddRect(ImVec2(bx, by), ImVec2(bx + bw, by + bh),
                    IM_COL32(60, 60, 60, 150), 6.0f, 0, 1.5f);

        // Fill Bar (Merah tema cheat)
        float fill_w = bw * t;
        if (fill_w > 0.0f) {
            if (fill_w < 12.0f) fill_w = 12.0f; // Minimal lebar untuk lengkungan
            dl->AddRectFilled(ImVec2(bx, by), ImVec2(bx + fill_w, by + bh),
                              IM_COL32(210, 20, 20, 255), 6.0f);
        }

        // Teks Label di kiri
        ImVec2 tsz_label = ImGui::CalcTextSize(label);
        dl->AddText(ImVec2(bx + 14.0f, by + (bh - tsz_label.y) / 2.0f),
                    IM_COL32(255, 255, 255, 255), label);

        // Teks Nilai (Value) di kanan
        char vbuf[16]; snprintf(vbuf, sizeof(vbuf), "%.0f", *v);
        ImVec2 tsz_val = ImGui::CalcTextSize(vbuf);
        dl->AddText(ImVec2(bx + bw - 14.0f - tsz_val.x, by + (bh - tsz_val.y) / 2.0f),
                    IM_COL32(255, 255, 255, 255), vbuf);

        ImGui::PopStyleVar();
    };

    auto ItemSliderInt = [&](const char* label, int* v, int vmin, int vmax) {
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0, 0));
        float  rowH   = 44.0f;
        ImVec2 cp     = ImGui::GetCursorScreenPos();
        float  clickW = winSize.x - 32.0f;
        
        char btnId[80]; snprintf(btnId, sizeof(btnId), "##sli_%s", label);
        
        float  bx = cp.x + 12.0f;
        float  by = cp.y + 4.0f;
        float  bw = clickW - 20.0f;
        float  bh = rowH - 8.0f;
        
        ImGui::InvisibleButton(btnId, ImVec2(clickW, rowH));
        bool active = ImGui::IsItemActive();
        if (active) {
            float mouse_x = ImGui::GetIO().MousePos.x;
            float t = (mouse_x - bx) / bw;
            if (t < 0.0f) t = 0.0f;
            if (t > 1.0f) t = 1.0f;
            *v = vmin + (int)(t * (vmax - vmin) + 0.5f);
        }

        float t = (float)(*v - vmin) / (float)(vmax - vmin);
        if (t < 0.0f) t = 0.0f;
        if (t > 1.0f) t = 1.0f;

        // BG Bar
        dl->AddRectFilled(ImVec2(bx, by), ImVec2(bx + bw, by + bh),
                          IM_COL32(20, 20, 20, 255), 6.0f);
        // Border
        dl->AddRect(ImVec2(bx, by), ImVec2(bx + bw, by + bh),
                    IM_COL32(60, 60, 60, 150), 6.0f, 0, 1.5f);

        // Fill Bar merah
        float fill_w = bw * t;
        if (fill_w > 0.0f) {
            if (fill_w < 12.0f) fill_w = 12.0f;
            dl->AddRectFilled(ImVec2(bx, by), ImVec2(bx + fill_w, by + bh),
                              IM_COL32(210, 20, 20, 255), 6.0f);
        }

        // Teks Label (Kiri)
        ImVec2 tsz_label = ImGui::CalcTextSize(label);
        dl->AddText(ImVec2(bx + 14.0f, by + (bh - tsz_label.y) / 2.0f),
                    IM_COL32(255, 255, 255, 255), label);

        // Teks Value (Kanan)
        char vbuf[16]; snprintf(vbuf, sizeof(vbuf), "%d", *v);
        ImVec2 tsz_val = ImGui::CalcTextSize(vbuf);
        dl->AddText(ImVec2(bx + bw - 14.0f - tsz_val.x, by + (bh - tsz_val.y) / 2.0f),
                    IM_COL32(255, 255, 255, 255), vbuf);

        ImGui::PopStyleVar();
    };

    // ── Helper: ItemColorSlider (Untuk ESP Color, preview dot & teks di dalam) ──
    auto ItemColorSlider = [&](const char* label, int* v, int vmin, int vmax, const ImU32* colors, const char** names) {
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0, 0));
        float  rowH   = 44.0f;
        ImVec2 cp     = ImGui::GetCursorScreenPos();
        float  clickW = winSize.x - 32.0f;
        
        char btnId[80]; snprintf(btnId, sizeof(btnId), "##slic_%s", label);
        
        float  bx = cp.x + 12.0f;
        float  by = cp.y + 4.0f;
        float  bw = clickW - 20.0f;
        float  bh = rowH - 8.0f;
        
        ImGui::InvisibleButton(btnId, ImVec2(clickW, rowH));
        bool active = ImGui::IsItemActive();
        if (active) {
            float mouse_x = ImGui::GetIO().MousePos.x;
            float t = (mouse_x - bx) / bw;
            if (t < 0.0f) t = 0.0f;
            if (t > 1.0f) t = 1.0f;
            *v = vmin + (int)(t * (vmax - vmin) + 0.5f);
        }

        float t = (float)(*v - vmin) / (float)(vmax - vmin);
        if (t < 0.0f) t = 0.0f;
        if (t > 1.0f) t = 1.0f;

        // BG Bar
        dl->AddRectFilled(ImVec2(bx, by), ImVec2(bx + bw, by + bh),
                          IM_COL32(20, 20, 20, 255), 6.0f);
        // Border
        dl->AddRect(ImVec2(bx, by), ImVec2(bx + bw, by + bh),
                    IM_COL32(60, 60, 60, 150), 6.0f, 0, 1.5f);

        // Fill Bar merah
        float fill_w = bw * t;
        if (fill_w > 0.0f) {
            if (fill_w < 12.0f) fill_w = 12.0f;
            dl->AddRectFilled(ImVec2(bx, by), ImVec2(bx + fill_w, by + bh),
                              IM_COL32(210, 20, 20, 255), 6.0f);
        }

        // Teks Label (Kiri)
        ImVec2 tsz_label = ImGui::CalcTextSize(label);
        dl->AddText(ImVec2(bx + 14.0f, by + (bh - tsz_label.y) / 2.0f),
                    IM_COL32(255, 255, 255, 255), label);

        // Color Dot & Name (Kanan)
        int ci = *v;
        if (ci < vmin) ci = vmin;
        if (ci > vmax) ci = vmax;
        
        ImVec2 tsz_val = ImGui::CalcTextSize(names[ci]);
        float right_content_w = tsz_val.x + 22.0f; // 14px dot + 8px spacing + text
        float rx = bx + bw - 14.0f - right_content_w;
        float ry = by + (bh - tsz_val.y) / 2.0f;
        
        // Draw dot
        dl->AddCircleFilled(ImVec2(rx + 7.0f, by + bh / 2.0f), 7.0f, colors[ci]);
        dl->AddCircle(ImVec2(rx + 7.0f, by + bh / 2.0f), 7.0f, IM_COL32(255,255,255,80), 12, 1.0f);
        
        // Draw text
        dl->AddText(ImVec2(rx + 22.0f, ry), IM_COL32(255, 255, 255, 255), names[ci]);

        ImGui::PopStyleVar();
    };


    // ════════════════════════════════════════════════════
    // STATE MACHINE
    // ════════════════════════════════════════════════════
    if (g_appState == 0) {
        // ── HALAMAN AWAL (TANPA LOGIN) ──
        ImGui::Dummy(ImVec2(0, 40));

        float bw0     = winSize.x - 60.0f;
        float startX0 = (winSize.x - bw0) / 2.0f;

        // ── PUSH MERAH UNTUK BUTTON ──
        ImGui::PushStyleColor(ImGuiCol_Button,        IM_COL32(220, 20, 20, 255));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, IM_COL32(255, 50, 50, 255));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive,  IM_COL32(180, 10, 10, 255));
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 8.0f);

        // ── LOAD: langsung ke menu tanpa login ──
        ImGui::SetCursorPosX(startX0);
        if (ImGui::Button(O("LOAD"), ImVec2(bw0, 55))) {
            GetProses();
            g_appState = 1;
            g_loadingProgress = 0.0f;
        }

        ImGui::PopStyleVar();
        ImGui::PopStyleColor(3);

#if 0
        /* ── LOGIN LAMA DINONAKTIFKAN (ganti #if 0 -> #if 1 utk aktifkan lagi) ── */
        // ── HALAMAN AWAL (LOGIN) ──
        ImGui::Dummy(ImVec2(0, 20));

        static char licenseKey[128] = "";
        static int  loginStatus     = 0; // 0=default, 1=success, 2=failed, 3=empty, 4=processing, 5=pasted, 6=paste_fail

        // Sinkronisasi status dari tombol paste (Processing)
        if (g_pasteStatus.load() == 1) {
            loginStatus = 4;
            g_pasteStatus.store(0);
        }

        // ── Apply paste result dari background thread ──
        if (g_pastePending.load()) {
            g_pastePending.store(false);
            if (strlen(g_pasteResult) > 0) {
                strncpy(licenseKey, g_pasteResult, sizeof(licenseKey) - 1);
                licenseKey[sizeof(licenseKey) - 1] = '\0';
                loginStatus = 5; // Key pasted
            } else {
                loginStatus = 6; // Paste failed
            }
        }

        // ── AUTO-LOGIN (Satu kali cek saat awal) ──
        if (!g_autoLoginChecked) {
            g_autoLoginChecked = true;
            std::string savedToken = KiwAuth::LoadSavedToken();
            if (!savedToken.empty()) {
                loginStatus = 4; // Processing Auto-Login
                std::thread([savedToken]() {
                    std::string hwid = KiwAuth::GetHWID();
                    std::string resp = KiwAuth::ConsumeToken(savedToken, hwid);
                    if (KiwAuth::GetJsonBool(resp, (const char*)O("valid"))) {
                        std::string nextToken = KiwAuth::GetJsonString(resp, (const char*)O("next_token"));
                        if (!nextToken.empty()) KiwAuth::SaveToken(nextToken);
                        g_authStatus.store(1); // Success
                    } else {
                        std::string reason = KiwAuth::GetJsonString(resp, (const char*)O("reason"));
                        if (reason.empty()) reason = "UNKNOWN_OR_EMPTY";
                        strncpy(g_authReason, reason.c_str(), sizeof(g_authReason) - 1);

                        if      (resp.empty())                          g_authStatus.store(6); // server error
                        else if (reason == "expired")                   g_authStatus.store(3); // expired
                        else if (reason == "banned")                    g_authStatus.store(4); // banned
                        else if (reason == "max_device")                g_authStatus.store(5); // max device
                        else if (reason == "token_invalid")             g_authStatus.store(2); // invalid
                        else                                            g_authStatus.store(2); // default
                    }
                    g_authPending.store(true);
                }).detach();
            }
        }

        // ── Apply auth result dari background thread ──
        if (g_authPending.load()) {
            g_authPending.store(false);
            int st = g_authStatus.load();
            if (st == 1) {
                loginStatus = 1; // LOGIN BERHASIL
                GetProses();
                g_appState = 1;
                g_loadingProgress = 0.0f;
            } else if (st == 3)  { loginStatus = 7;  // EXPIRED
            } else if (st == 4)  { loginStatus = 8;  // BANNED
            } else if (st == 5)  { loginStatus = 9;  // MAX DEVICE
            } else if (st == 6)  { loginStatus = 10; // SERVER ERROR
            } else               { loginStatus = 2;  // INVALID (default fail)
            }
        }

        float bw     = winSize.x - 60.0f;
        float startX = (winSize.x - bw) / 2.0f;

        // ── PUSH MERAH UNTUK SEMUA BUTTON ──
        ImGui::PushStyleColor(ImGuiCol_Button,        IM_COL32(220, 20, 20, 255));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, IM_COL32(255, 50, 50, 255));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive,  IM_COL32(180, 10, 10, 255));
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 8.0f);

        // --- INPUT LICENSE ---
        ImGui::SetCursorPosX(startX);
        ImGui::TextColored(ImVec4(0.8f, 0.8f, 0.8f, 1.0f), O("INPUT LICENSE KEY:"));
        ImGui::SetCursorPosX(startX);
        ImGui::PushStyleColor(ImGuiCol_FrameBg, IM_COL32(30, 30, 30, 255));
        ImGui::PushStyleColor(ImGuiCol_Text,    IM_COL32(255, 255, 255, 255));
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 4.0f);
        ImGui::PushItemWidth(bw);
        ImGui::InputText(O("##LicenseInput"), licenseKey, sizeof(licenseKey));
        ImGui::PopItemWidth();
        ImGui::PopStyleVar();
        ImGui::PopStyleColor(2);

        // --- STATUS TEXT — SINKRON DENGAN SERVER ---
        ImGui::Dummy(ImVec2(0, 12));
        {
            const char* msg; ImVec4 col;
            switch(loginStatus) {
                case 0:  msg = O("MASUKKAN LICENSE KEY ANDA");        col = ImVec4(0.7f, 0.7f, 0.7f, 1.0f); break;
                case 1:  msg = O("LOGIN BERHASIL!");                  col = ImVec4(0.2f, 1.0f, 0.2f, 1.0f); break;
                case 2:  msg = O("KEY TIDAK DITEMUKAN / INVALID");    col = ImVec4(1.0f, 0.2f, 0.2f, 1.0f); break;
                case 3:  msg = O("MASUKKAN KEY TERLEBIH DAHULU!");    col = ImVec4(1.0f, 1.0f, 0.0f, 1.0f); break;
                case 4:  msg = O("MEMVERIFIKASI KE SERVER...");       col = ImVec4(0.2f, 0.8f, 1.0f, 1.0f); break;
                case 5:  msg = O("KEY BERHASIL DI-PASTE!");           col = ImVec4(0.2f, 1.0f, 0.2f, 1.0f); break;
                case 6:  msg = O("GAGAL PASTE CLIPBOARD");            col = ImVec4(1.0f, 0.3f, 0.3f, 1.0f); break;
                case 7:  msg = O("KEY SUDAH EXPIRED!");               col = ImVec4(1.0f, 0.5f, 0.0f, 1.0f); break;
                case 8:  msg = O("DEVICE INI DIBANNED!");             col = ImVec4(1.0f, 0.0f, 0.0f, 1.0f); break;
                case 9:  msg = O("MAX PERANGKAT TERCAPAI!");          col = ImVec4(1.0f, 0.5f, 0.0f, 1.0f); break;
                case 10: msg = O("GAGAL TERHUBUNG KE SERVER!");       col = ImVec4(1.0f, 0.3f, 0.3f, 1.0f); break;
                default: msg = O("MASUKKAN LICENSE KEY ANDA");        col = ImVec4(0.7f, 0.7f, 0.7f, 1.0f); break;
            }
            float tw = ImGui::CalcTextSize(msg).x;
            ImGui::SetCursorPosX((winSize.x - tw) / 2.0f);
            ImGui::TextColored(col, "%s", msg);


        }
        ImGui::Dummy(ImVec2(0, 12));

        // --- PASTE KEY ---
        ImGui::SetCursorPosX(startX);
        if (ImGui::Button(O("PASTE KEY"), ImVec2(bw, 45))) {
            // Set status ke Processing
            g_pasteStatus.store(1);
            // Bersihkan hasil lama
            memset(g_pasteResult, 0, sizeof(g_pasteResult));

            // ══════════════════════════════════════════════════════════
            // PASTE THREAD — akses g_pastePending & g_pasteResult
            // yang GLOBAL (tidak perlu capture di lambda)
            // ══════════════════════════════════════════════════════════
            std::thread([]() {
                const char* scriptFile = O("/data/local/tmp/kw_paste.sh");
                const char* outFile    = "/data/local/tmp/kw_clip.txt";

                // Hapus file lama
                remove(outFile);

                // ── Tulis shell script yang EXTRACT text dari clipboard ──
                // Script menggunakan sed untuk mengambil teks antara {T: dan }
                // Output file HANYA berisi teks key — tidak perlu C++ parsing
                FILE* sh = fopen(scriptFile, "w");
                if (sh) {
                    // Isi script:
                    // 1. Coba dumpsys clipboard + sed extraction
                    // 2. Jika gagal, coba grep extraction
                    // 3. Tulis hasil ke outFile (hanya teksnya, bukan raw dump)
                    fprintf(sh, "#!/system/bin/sh\n");
                    fprintf(sh, "R=$(dumpsys clipboard 2>/dev/null | sed -n 's/.*{T:\\([^}]*\\)}.*/\\1/p' | head -1)\n");
                    fprintf(sh, "if [ -z \"$R\" ]; then\n");
                    fprintf(sh, "  R=$(dumpsys clipboard 2>/dev/null | grep -oE 'T:[^}]+' | head -1 | sed 's/^T://')\n");
                    fprintf(sh, "fi\n");
                    fprintf(sh, "if [ -z \"$R\" ]; then\n");
                    fprintf(sh, "  R=$(dumpsys clipboard 2>/dev/null | grep 'text=' | sed 's/.*text=//;s/[,)].*//' | head -1)\n");
                    fprintf(sh, "fi\n");
                    fprintf(sh, "printf '%%s' \"$R\" > %s\n", outFile);
                    fclose(sh);
                    chmod(scriptFile, 0755);

                    // Jalankan script SECARA LANGSUNG (karena injektor sudah berjalan sebagai root)
                    // HINDARI su -c karena bisa memicu prompt Magisk yang freeze di background
                    system(O("sh /data/local/tmp/kw_paste.sh 2>/dev/null"));
                } else {
                    // Fallback: langsung dump raw
                    system(O("/system/bin/dumpsys clipboard > /data/local/tmp/kw_clip.txt 2>/dev/null"));
                    system(O("/system/bin/service call clipboard 2 > /data/local/tmp/kw_clip_svc.txt 2>/dev/null"));
                }

                // Tunggu file siap (max 1500ms = 150 x 10ms)
                for (int w = 0; w < 150; w++) {
                    struct stat st = {};
                    if (stat(outFile, &st) == 0 && st.st_size >= 1) break;
                    usleep(10000);
                }

                char buf[256] = {};

                // Baca hasil — jika script sukses, file HANYA berisi teks key
                FILE* f = fopen(outFile, "r");
                if (f) {
                    if (fgets(buf, sizeof(buf), f)) {
                        // Trim newline & trailing spaces
                        int len = (int)strlen(buf);
                        while (len > 0 && (buf[len-1] == '\n' || buf[len-1] == '\r' ||
                                           buf[len-1] == ' '  || buf[len-1] == '}')) {
                            buf[--len] = 0;
                        }
                    }
                    fclose(f);
                }

                // Jika kosong → Coba baca dari service call clipboard 2
                if (strlen(buf) < 1) {
                    FILE* sf = fopen("/data/local/tmp/kw_clip_svc.txt", "r");
                    if (sf) {
                        char line[512];
                        char extracted[256] = {};
                        int exIdx = 0;
                        while (fgets(line, sizeof(line), sf)) {
                            // Format: 0x00000000: 00000000 00000000 ... '...t.e.x.t...'
                            char* quote1 = strchr(line, '\'');
                            if (quote1) {
                                char* quote2 = strchr(quote1 + 1, '\'');
                                if (quote2) {
                                    for (char* p = quote1 + 1; p < quote2; p++) {
                                        if (*p != '.' && *p != ' ' && *p != '\n') {
                                            if (exIdx < 250) extracted[exIdx++] = *p;
                                        }
                                    }
                                }
                            }
                        }
                        fclose(sf);
                        if (exIdx > 0) {
                            extracted[exIdx] = '\0';
                            strncpy(buf, extracted, sizeof(buf) - 1);
                        }
                    }
                }

                // Fallback terakhir: baca file key manual dari sdcard
                if (strlen(buf) < 1) {
                    const char* paths[] = {
                        O("/sdcard/kiwkey.txt"),
                        O("/storage/emulated/0/kiwkey.txt"),
                        O("/data/local/tmp/kiwkey.txt"),
                        O("/sdcard/Download/kiwkey.txt")
                    };
                    for (int i = 0; i < 4; i++) {
                        FILE* kf = fopen(paths[i], "r");
                        if (kf) {
                            if (fgets(buf, sizeof(buf), kf)) {
                                buf[strcspn(buf, "\n\r")] = 0; // trim newline
                            }
                            fclose(kf);
                            if (strlen(buf) > 0) break;
                        }
                    }
                }

                // Simpan hasil ke GLOBAL variable (aman diakses thread lain)
                strncpy(g_pasteResult, buf, sizeof(g_pasteResult) - 1);
                g_pastePending.store(true); // sinyal ke main thread
            }).detach();
        }

        ImGui::Dummy(ImVec2(0, 6));


        // --- LOGIN ---
        ImGui::SetCursorPosX(startX);
        if (ImGui::Button(O("LOGIN"), ImVec2(bw, 55))) {
            if (strlen(licenseKey) == 0) {
                loginStatus = 3;
            } else {
                loginStatus = 4; // MEMVERIFIKASI KE SERVER...
                std::string keyCopy = licenseKey;
                std::thread([keyCopy]() {
                    std::string hwid  = KiwAuth::GetHWID();
                    std::string brand = KiwAuth::GetBrand();
                    std::string resp  = KiwAuth::Login(keyCopy, hwid, brand);

                    /* ::WriteLog("[Auth] Full JSON resp: %s", resp.c_str()); */

                    if (KiwAuth::GetJsonBool(resp, (const char*)O("valid"))) {
                        // ── LOGIN SUKSES ──
                        std::string token = KiwAuth::GetJsonString(resp, (const char*)O("token"));
                        if (!token.empty()) KiwAuth::SaveToken(token);
                        g_authStatus.store(1); // SUCCESS
                    } else {
                        // ── LOGIN GAGAL — parse reason dari server ──
                        std::string reason = KiwAuth::GetJsonString(resp, (const char*)O("reason"));
                        /* ::WriteLog("[Auth] Reason: %s", reason.c_str()); */
                        if (reason.empty()) reason = "UNKNOWN_OR_EMPTY";
                        strncpy(g_authReason, reason.c_str(), sizeof(g_authReason) - 1);

                        if      (resp.empty())                          g_authStatus.store(6); // server error
                        else if (reason == "expired")                   g_authStatus.store(3); // expired
                        else if (reason == "banned")                    g_authStatus.store(4); // banned
                        else if (reason == "max_device")                g_authStatus.store(5); // max device
                        else if (reason == "not_found" || reason == "invalid") g_authStatus.store(2); // invalid
                        else                                            g_authStatus.store(2); // default: invalid
                    }
                    g_authPending.store(true);
                }).detach();
            }
        }

        ImGui::Dummy(ImVec2(0, 6));

        // --- SOSMED (dihapus: rebrand, tanpa link eksternal) ---

        // ── POP MERAH ──
        ImGui::PopStyleVar();
        ImGui::PopStyleColor(3);
#endif

    } else if (g_appState == 1) {
        // ── HALAMAN LOADING ──
        g_loadingProgress += dt * 40.0f;
        if (g_loadingProgress >= 100.0f) { g_loadingProgress = 100.0f; g_appState = 2; }

        ImVec2 center = ImVec2(winPos.x + winSize.x / 2.0f, winPos.y + winSize.y / 2.0f - 20.0f);
        float  radius = 55.0f;

        // Track latar
        dl->PathClear();
        dl->PathArcTo(center, radius, 0, IM_PI * 2.0f, 48);
        dl->PathStroke(IM_COL32(50, 50, 50, 255), 0, 9.0f);

        // Arc progress merah
        dl->PathClear();
        dl->PathArcTo(center, radius, -IM_PI / 2.0f,
                      -IM_PI / 2.0f + (g_loadingProgress / 100.0f) * IM_PI * 2.0f, 48);
        dl->PathStroke(IM_COL32(220, 20, 20, 255), 0, 9.0f);

        // Angka persen
        char pct[16]; snprintf(pct, sizeof(pct), "%.0f%%", g_loadingProgress);
        ImVec2 psz = ImGui::CalcTextSize(pct);
        dl->AddText(ImVec2(center.x - psz.x / 2, center.y - psz.y / 2),
                    IM_COL32(255, 255, 255, 255), pct);

        const char* loadTxt = O("INJECTING...");
        ImVec2 lsz = ImGui::CalcTextSize(loadTxt);
        dl->AddText(ImVec2(center.x - lsz.x / 2, center.y + radius + 22),
                    IM_COL32(180, 180, 180, 255), loadTxt);

    } else {
        // ── MAIN MENU (g_appState == 2) ──

        // Scroll area agar header sticky
        ImGui::BeginChild(O("##ScrollArea"), ImVec2(0, 0), false, ImGuiWindowFlags_None);

        // ═══════════ AIM ═══════════
        SectionLabel(O("MENU AIM"));

        // ── BYPASS DNS ──
        {
            // Apply hasil dari background thread ke UI thread
            if (g_bypassPending.load()) {
                g_bypassPending.store(false);
                dnsBypassActive = g_bypassPendingVal.load();
                g_bypassWorking.store(false);
            }

            bool prevBypass = enableDNSRedirect;
            ItemCheck(O("Bypass ( LOBY )"), &enableDNSRedirect);
            if (enableDNSRedirect != prevBypass && !g_bypassWorking.load()) {
                g_bypassWorking.store(true);
                bool wantOn = enableDNSRedirect;
                std::thread([wantOn]() {
                    if (wantOn) {
                        int success = 0;
                        const char* cmds[] = {
                            "iptables -F", "ip6tables -F",
                            "iptables -A OUTPUT -p tcp --dport 80 -j DROP",
                            "iptables -A OUTPUT -p tcp --dport 443 -j DROP",
                            "iptables -A OUTPUT -d 34.0.0.0/8 -j DROP",
                            "iptables -A OUTPUT -d 35.0.0.0/8 -j DROP",
                            "iptables -A OUTPUT -d 142.250.0.0/15 -j DROP",
                            "iptables -A OUTPUT -d 172.217.0.0/16 -j DROP",
                            "iptables -A OUTPUT -d 216.58.0.0/15 -j DROP",
                            "iptables -A OUTPUT -d 8.8.8.8 -j DROP",
                            "iptables -A OUTPUT -d 8.8.4.4 -j DROP",
                            "iptables -A OUTPUT -d 1.1.1.1 -j DROP",
                            "iptables -A OUTPUT -d 94.140.14.14 -j DROP",
                            "iptables -A OUTPUT -d 94.140.15.15 -j DROP",
                            "ip6tables -A OUTPUT -d 2606:4700::/32 -j DROP",
                            "ip6tables -A OUTPUT -d 2404:6800::/32 -j DROP",
                            "ip6tables -A OUTPUT -d 2a00:1450::/32 -j DROP",
                            "ip6tables -A OUTPUT -d 2c0f:fb50::/32 -j DROP",
                            "iptables -A OUTPUT -d 13.0.0.0/8 -j DROP",
                            "iptables -A OUTPUT -d 104.0.0.0/8 -j DROP",
                            "iptables -A OUTPUT -d 150.0.0.0/8 -j DROP",
                            "iptables -A OUTPUT -p tcp --dport 8080 -j DROP",
                            "iptables -A OUTPUT -p tcp --dport 8443 -j DROP",
                            "iptables -A OUTPUT -p tcp --dport 8880 -j DROP",
                            "iptables -A OUTPUT -p tcp --dport 8888 -j DROP",
                            "iptables -A OUTPUT -p tcp --dport 8000 -j DROP",
                            "iptables -A OUTPUT -p tcp --dport 3128 -j DROP",
                            "iptables -A OUTPUT -p udp --dport 53 ! -d 94.140.15.16 -j DROP",
                            "iptables -A OUTPUT -p tcp --dport 53 ! -d 94.140.14.15 -j DROP",
                            "iptables -A OUTPUT -p icmp --icmp-type echo-request -j DROP",
                            "for iface in eth0 ppp0 rmnet0 rmnet1 pdpbr1; do setprop net.${iface}.dns1 185.228.168.10; setprop net.${iface}.dns2 185.228.168.11; done",
                            "setprop net.dns1 185.228.168.10",
                            "setprop net.dns2 185.228.168.11",
                            "setprop net.dns6 2a10:50c0::bad1:ff",
                            "setprop net.dns7 2a10:50c0::bad2:ff",
                            "iptables -t nat -A OUTPUT -p tcp --dport 53 -j DNAT --to-destination 94.140.14.15:53",
                            "iptables -t nat -A OUTPUT -p udp --dport 53 -j DNAT --to-destination 94.140.15.16:53",
                            "iptables -t nat -I OUTPUT -p tcp --dport 53 -j DNAT --to-destination 94.140.14.15:53",
                            "iptables -t nat -I OUTPUT -p udp --dport 53 -j DNAT --to-destination 94.140.15.16:53",
                            "iptables -A OUTPUT -j ACCEPT",
                            "ip6tables -A OUTPUT -j ACCEPT"
                        };
                        for (const char* cmd : cmds) {
                            std::string fullCmd = "su -c '" + std::string(cmd) + "'";
                            success += system(fullCmd.c_str());
                        }
                        g_bypassPendingVal.store(success == 0);
                    } else {
                        int resetSuccess = 0;
                        const char* resets[] = {
                            "iptables -t nat -F OUTPUT",
                            "iptables -F OUTPUT",
                            "ip6tables -F OUTPUT",
                            "for iface in eth0 ppp0 rmnet0 rmnet1 pdpbr1; do setprop net.${iface}.dns1 \"\"; setprop net.${iface}.dns2 \"\"; done",
                            "setprop net.dns1 \"\"",
                            "setprop net.dns2 \"\"",
                            "setprop net.dns6 \"\"",
                            "setprop net.dns7 \"\""
                        };
                        for (const char* r : resets) {
                            std::string fullReset = "su -c '" + std::string(r) + "'";
                            resetSuccess += system(fullReset.c_str());
                        }
                        g_bypassPendingVal.store(false);
                    }
                    g_bypassPending.store(true);
                }).detach();
            }

            // Status
            ImGui::Dummy(ImVec2(0, 2));
            ImGui::SetCursorPosX(16);
            if (g_bypassWorking.load()) {
                ImGui::TextColored(ImVec4(1.0f, 0.85f, 0.0f, 1.0f), O("[~] PROCESSING..."));
            } else {
                ImGui::TextColored(
                    dnsBypassActive ? ImVec4(0.0f, 1.0f, 0.0f, 1.0f) : ImVec4(1.0f, 0.0f, 0.0f, 1.0f),
                    dnsBypassActive ? O("[+] BYPASS ONLINE") : O("[-] BYPASS OFFLINE")
                );
            }
        }

        // BYPASS END



        // ItemCheck("Shuriken", &shuriken); // [DISABLED]
        ItemCheck(O("Aimbot legit"),           &aimbotDrag);
        ItemCheck(O("Silent Aim"),             &silentAim);
        ItemCheck(O("Silent 360"),             &silent360Enable);
        ItemCheck(O("Aimbot Rage"),            &aimbotRageEnable);
        ItemCheck(O("Ignore Knocked"),                  &silentIgnoreKnock);

        if (silentAim) {
            ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(8, 10));
            ImGui::SetCursorPosX(16);
            const char* modeNames[] = {"Silent: Body", "Silent: Legit", "Silent: Head"};
            ImGui::PushItemWidth(winSize.x - 30);
            ImGui::PushStyleColor(ImGuiCol_PopupBg, ImVec4(0.08f,0.08f,0.08f,1.0f));
            ImGui::Combo(O("##silentMode"), &silentMode, modeNames, 3);
            ImGui::PopStyleColor();
            ImGui::PopItemWidth();
            ImGui::PopStyleVar();
        }

        if (silent360Enable) {
            ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(8, 10));
            ImGui::SetCursorPosX(16);
            const char* mode360Names[] = {"Silent 360: Body", "Silent 360: Legit", "Silent 360: Head"};
            ImGui::PushItemWidth(winSize.x - 30);
            ImGui::PushStyleColor(ImGuiCol_PopupBg, ImVec4(0.08f,0.08f,0.08f,1.0f));
            ImGui::Combo(O("##silent360Mode"), &silent360Mode, mode360Names, 3);
            ImGui::PopStyleColor();
            ImGui::PopItemWidth();
            ImGui::PopStyleVar();
        }

        ItemSlider(O("FOV Radius"),   &silentFov,     50.0f, 500.0f);
        ItemSlider(O("Max Distance"), &silentMaxDist,  50.0f, 600.0f);

        if (aimbotRageEnable) {
            ItemSliderInt(O("Rage Smooth"), &aimbotRageSmooth, 0, 100);
        }

        // ═══════════ ESP ═══════════
        SectionLabel(O("ESP FEATURES"));
        ItemCheck(O("Show FOV Circle"), &showFovCircle);
        ItemCheck(O("Esp Box"),      &drawBox);
        ItemCheck(O("Esp Skeleton"), &drawSkeleton);
        ItemCheck(O("Esp Line"),     &drawLine);
        ItemCheck(O("Esp Name"),     &DrawIo[3]);
        ItemCheck(O("Esp Distance"), &drawDistance);
        ItemCheck(O("Esp Health"),   &drawHealth);
        ItemSlider(O("ESP Distance"), &disEsp, 50.0f, 500.0f);

        // ── ESP COLOR: Pilih dari 10 warna dengan slider ──
        {
            static const ImU32 colorDots[10] = {
                IM_COL32(255,255,255,255), IM_COL32(220,30,30,255),
                IM_COL32(50,230,50,255),   IM_COL32(50,120,255,255),
                IM_COL32(255,230,30,255),  IM_COL32(30,230,230,255),
                IM_COL32(255,140,30,255),  IM_COL32(255,80,180,255),
                IM_COL32(160,60,255,255),  IM_COL32(255,200,50,255),
            };
            static const char* colorNames[10] = {
                "Putih","Merah","Hijau","Biru","Kuning",
                "Cyan","Orange","Pink","Ungu","Emas"
            };
            
            // Slider khusus dengan preview warna dan teks di dalam silinder bagian kanan
            ItemColorSlider(O("ESP Color"), &espColorIndex, 0, 9, colorDots, colorNames);
        }


        // ═══════════ SYSTEM ═══════════
        SectionLabel(O("SYSTEM & INFO"));

        // ── GAME TIMER ──
        {
            // Pakai lebar AKTUAL content area, bukan winSize (parent)
            float avail = ImGui::GetContentRegionAvail().x;
            float btnW  = avail - 32.0f;
            float btnX  = 16.0f;

            // Reset button
            ImGui::PushStyleColor(ImGuiCol_Button,        IM_COL32(30, 30, 30, 255));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, IM_COL32(60, 60, 60, 255));
            ImGui::PushStyleColor(ImGuiCol_ButtonActive,  IM_COL32(20, 20, 20, 255));
            ImGui::PushStyleColor(ImGuiCol_Border,        IM_COL32(100, 100, 100, 150));
            ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.0f);
            ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 4.0f);
            ImGui::SetCursorPosX(btnX);
            if (ImGui::Button(O("Reset Waktu"), ImVec2(btnW, 36))) {
                timerStart = std::chrono::steady_clock::now();
            }
            ImGui::PopStyleVar(2);
            ImGui::PopStyleColor(4);

            // Dropdown posisi — pakai lebar yang sama
            ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(8, 10));
            ImGui::SetCursorPosX(btnX);
            ImGui::PushItemWidth(btnW);
            ImGui::PushStyleColor(ImGuiCol_PopupBg, ImVec4(0.08f,0.08f,0.08f,1.0f));
            const char* corners[] = {O("Top-Left"), O("Top-Right"), O("Bottom-Left"), O("Bottom-Right")};
            ImGui::Combo(O("##timerCorner"), &timerCorner, corners, 4);
            ImGui::PopStyleColor();
            ImGui::PopItemWidth();
            ImGui::PopStyleVar();
        }

        ImGui::Dummy(ImVec2(0, 4));

        // ── EXIT PROGRAM (graceful, background thread) ──
        {
            // Cek progress exit di background
            if (g_exitRequested.load()) {
                int stage = g_exitStage.load();
                const char* stageMsg =
                    stage == 1 ? O("Stopping cheat...") :
                    stage == 2 ? (g_selectedGame == 1 ? O("Closing FreeFire MAX...") : O("Closing FreeFire...")) :
                    stage == 3 ? O("Resetting bypass...") :
                    stage == 4 ? O("Done!") : O("Exiting...");
                ImGui::SetCursorPosX(16);
                ImGui::TextColored(ImVec4(1.0f, 0.6f, 0.0f, 1.0f), "%s", stageMsg);
                if (stage == 4) {
                    // Semua selesai, baru exit proses
                    std::this_thread::sleep_for(std::chrono::milliseconds(300));
                    exit(0);
                }
            } else {
                float avail = ImGui::GetContentRegionAvail().x;
                float btnW  = avail - 32.0f;
                float btnX  = 16.0f;

                ImGui::PushStyleColor(ImGuiCol_Button,        IM_COL32(20, 20, 20, 255));
                ImGui::PushStyleColor(ImGuiCol_ButtonHovered, IM_COL32(40, 40, 40, 255));
                ImGui::PushStyleColor(ImGuiCol_ButtonActive,  IM_COL32(15, 15, 15, 255));
                ImGui::PushStyleColor(ImGuiCol_Border,        IM_COL32(210, 20, 20, 180));
                ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 2.0f);
                ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 8.0f);
                ImGui::SetCursorPosX(btnX);

                if (ImGui::Button(O("Exit Program"), ImVec2(btnW, 45))) {
                    g_exitRequested.store(true);
                    g_exitStage.store(1);
                    // Jalankan proses exit bertahap di background thread
                    std::thread([]() {
                        // Tahap 1: Stop semua sistem cheat (reset values)
                        g_exitStage.store(1);
                        // Reset semua flag cheat ke default (aman)
                        shuriken      = false;
                        aimbotDrag    = false;
                        silentAim     = false;
                        drawBox       = false;
                        drawLine      = false;
                        drawHealth    = false;
                        drawDistance  = false;
                        drawSkeleton  = false;
                        DrawIo[3]     = false;
                        std::this_thread::sleep_for(std::chrono::milliseconds(500));

                        // Tahap 2: Kill target game
                        g_exitStage.store(2);
                        if (g_selectedGame == 1) {
                            system(O("su -c 'am force-stop com.dts.freefiremax'"));
                        } else {
                            system(O("su -c 'am force-stop com.dts.freefireth'"));
                        }
                        system(O("su -c 'am force-stop com.garena.msng'"));
                        std::this_thread::sleep_for(std::chrono::milliseconds(600));

                        // Tahap 3: Reset bypass (off otomatis)
                        g_exitStage.store(3);
                        if (dnsBypassActive) {
                            const char* resets[] = {
                                "iptables -t nat -F OUTPUT",
                                "iptables -F OUTPUT",
                                "ip6tables -F OUTPUT",
                                "for iface in eth0 ppp0 rmnet0 rmnet1 pdpbr1; do setprop net.${iface}.dns1 \"\"; setprop net.${iface}.dns2 \"\"; done",
                                "setprop net.dns1 \"\"",
                                "setprop net.dns2 \"\"",
                                "setprop net.dns6 \"\"",
                                "setprop net.dns7 \"\""
                            };
                            for (const char* r : resets) {
                                std::string cmd = "su -c '" + std::string(r) + "'";
                                system(cmd.c_str());
                            }
                            dnsBypassActive = false;
                            enableDNSRedirect = false;
                        }
                        std::this_thread::sleep_for(std::chrono::milliseconds(400));

                        // Tahap 4: Selesai, signal ke UI untuk exit
                        g_exitStage.store(4);
                    }).detach();
                }

                ImGui::PopStyleVar(2);
                ImGui::PopStyleColor(4);
            }
        }

        ImGui::Dummy(ImVec2(0, 4));
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(8, 8));
        ImGui::SetCursorPosX(16);
        ImGui::TextColored(ImVec4(0.6f,0.6f,0.6f,1), O("Game: %s"), GetTargetDisplayName());
        ImGui::SetCursorPosX(16);
        ImGui::TextColored(ImVec4(0.6f,0.6f,0.6f,1), O("PID: %d"), pid);
        ImGui::SetCursorPosX(16);
        ImGui::TextColored(ImVec4(0.6f,0.6f,0.6f,1), O("Base: 0x%lX"), il2cpp);
        ImGui::PopStyleVar();
        ImGui::Dummy(ImVec2(0, 10));

        ImGui::EndChild();
    }

    g_window = ImGui::GetCurrentWindow();
    ImGui::End();

    ImGui::PopStyleColor(17);
    ImGui::PopStyleVar(7);
}

int main() {
    // ── Anti-crack protection — must be first ─────────────────────
    AC_Init();
    // ──────────────────────────────────────────────────────────────
    /* WriteLog("======================================"); */
    /* WriteLog("[+] Injektor Dimulai"); */

    // ═══ ANSI COLORS ═══
    #define T_RED    "\033[1;31m"
    #define T_GRN    "\033[1;32m"
    #define T_YLW    "\033[1;33m"
    #define T_CYN    "\033[1;36m"
    #define T_WHT    "\033[1;37m"
    #define T_RST    "\033[0m"
    #define T_CLR    "\033[2J\033[H"

    // Animated print (char by char dengan delay)
    auto anim = [](const char* s, int us = 9000) {
        for (int i = 0; s[i]; i++) {
            putchar(s[i]);
            fflush(stdout);
            if (us > 0) usleep(us);
        }
    };

    auto readIntChoice = []() -> int {
        char buf[64];
        if (!fgets(buf, sizeof(buf), stdin)) return 0;
        int val = 0;
        if (sscanf(buf, "%d", &val) == 1) return val;
        return 0;
    };

    auto selectGameMenu = [&](bool animate) {
        int gameChoice = 0;
        while (gameChoice != 1 && gameChoice != 2) {
            printf(T_CLR);
            fflush(stdout);
            if (animate) {
                anim(T_WHT "  +-------------------------------------------------+\n" T_RST, 0);
                anim(T_WHT "  |  " T_RST, 0); anim(T_CYN "BYTE FORCE   --  KERNEL ENGINE v1.0" T_RST, 18000);
                anim(T_WHT "  |\n" T_RST, 0);
                anim(T_WHT "  |  " T_RST, 0); anim(T_CYN "         PILIH TARGET GAME         " T_RST, 18000);
                anim(T_WHT "  |\n" T_RST, 0);
                anim(T_WHT "  +-------------------------------------------------+\n" T_RST, 0);
                animate = false;
            } else {
                printf(T_WHT
                    "  +-------------------------------------------------+\n"
                    "  |  " T_CYN "BYTE FORCE   --  KERNEL ENGINE v1.0" T_WHT "  |\n"
                    "  |  " T_CYN "         PILIH TARGET GAME         " T_WHT "  |\n"
                    "  +-------------------------------------------------+\n" T_RST);
            }
            printf("\n");
            printf(T_WHT
                "  +-------------------------------------------------+\n"
                "  |  [1]  Free Fire MAX       (offset_ffmax.h)      |\n"
                "  |  [2]  Free Fire Original  (offset_ff.h)         |\n"
                "  +-------------------------------------------------+\n" T_RST "\n");
            printf(T_WHT "  >> Pilih Game [1/2]: " T_RST);
            fflush(stdout);

            gameChoice = readIntChoice();
            if (gameChoice != 1 && gameChoice != 2) {
                printf(T_RED "\n  [!] Pilihan tidak valid! Masukkan 1 atau 2.\n" T_RST);
                fflush(stdout);
                sleep(1);
            }
        }
        g_selectedGame = gameChoice;
        Offsets::SetupGameOffsets(GetTargetPackage());
    };

    // Pilih game terlebih dahulu di awal shell
    selectGameMenu(true);

    bool firstRun = true;
    int  choice   = 0;

    do {
        // Bersihkan layar
        printf(T_CLR);
        fflush(stdout);

        char targetLine[96];
        snprintf(targetLine, sizeof(targetLine), "     Target : %-22s", GetTargetDisplayName());

        if (firstRun) {
            // Subtitle animated
            anim(T_WHT "  +-------------------------------------------------+\n" T_RST, 0);
            anim(T_WHT "  |  " T_RST, 0); anim(T_CYN "BYTE FORCE   --  KERNEL ENGINE v1.0" T_RST, 18000);
            anim(T_WHT "  |\n" T_RST, 0);
            anim(T_WHT "  |  " T_RST, 0); anim(T_CYN, 0); anim(targetLine, 14000); anim(T_RST, 0);
            anim(T_WHT "  |\n" T_RST, 0);
            anim(T_WHT "  +-------------------------------------------------+\n" T_RST, 0);
            printf("\n");

            // Warning animated
            anim(T_YLW "[!] PERINGATAN: KERNEL INI MASIH TAHAP UJI COBA.\n", 14000);
            anim("    TIDAK DISARANKAN MENGGUNAKAN AKUN UTAMA.\n" T_RST, 14000);
            printf("\n");

            // Game info animated
            { std::string _pkg = GetTargetPackage(); std::string _obb = GetTargetObbPath();
              std::string _l1 = std::string(T_CYN "  Package  : ") + _pkg + "\n";
              std::string _l2 = std::string("  OBB Path : ") + _obb + "\n";
              std::string _l3 = std::string("  Offsets  : ") + GetTargetOffsetLabel() + "\n" T_RST;
              anim(_l1.c_str(), 10000); anim(_l2.c_str(), 10000); anim(_l3.c_str(), 10000); }
            printf("\n");

            firstRun = false;
        } else {
            // Loop berikutnya — cetak cepat tanpa animasi
            printf(T_WHT
                "  +-------------------------------------------------+\n"
                "  |  " T_CYN "BYTE FORCE   --  KERNEL ENGINE v1.0" T_WHT "  |\n"
                "  |  " T_CYN "%s" T_WHT "  |\n"
                "  +-------------------------------------------------+\n" T_RST "\n",
                targetLine);
            printf(T_YLW "[!] PERINGATAN: KERNEL INI MASIH TAHAP UJI COBA.\n"
                   "    TIDAK DISARANKAN MENGGUNAKAN AKUN UTAMA.\n" T_RST "\n");
            { std::string _pkg2 = GetTargetPackage(); std::string _obb2 = GetTargetObbPath();
              std::string _s = std::string(T_CYN "  Package  : ") + _pkg2 +
                               "\n  OBB Path : " + _obb2 +
                               "\n  Offsets  : " + GetTargetOffsetLabel() + "\n" T_RST "\n";
              printf("%s", _s.c_str()); }
        }


        // ── MENU ──
        printf(T_WHT
            "  +-------------------------------------------------+\n"
            "  |  [1]  CONTINUE   -->  Lanjut ke Injeksi Game   |\n"
            "  |  [2]  EXIT       -->  Keluar & Kill Program     |\n"
            "  |  [3]  CLEAN      -->  Clear Cache & Reset Bypass|\n"
            "  |  [4]  GANTI GAME -->  Pilih Ulang FF MAX / FF   |\n"
            "  +-------------------------------------------------+\n" T_RST "\n");
        printf(T_WHT "  >> Pilih [1/2/3/4]: " T_RST);
        fflush(stdout);

        choice = readIntChoice();

        if (choice == 2) {
            // ═══ EXIT LANGSUNG ═══
            printf(T_RED "\n  [!] Exiting...\n" T_RST);
            fflush(stdout);
            // Reset bypass & kill proses
            system(O("su -c 'iptables -F OUTPUT; iptables -t nat -F OUTPUT; ip6tables -F OUTPUT' 2>/dev/null"));
            system(O("pkill -f test.sh 2>/dev/null"));
            _exit(0); // langsung exit tanpa delay

        } else if (choice == 3) {
            // ═══ CLEAN CACHE — lalu kembali ke menu ═══
            printf(T_YLW "\n  [~] Membersihkan cache & reset bypass...\n" T_RST);
            fflush(stdout);
            system(O("su -c 'iptables -F OUTPUT 2>/dev/null; iptables -t nat -F OUTPUT 2>/dev/null; ip6tables -F OUTPUT 2>/dev/null'"));
            system(O("su -c 'setprop net.dns1 \"\" 2>/dev/null; setprop net.dns2 \"\" 2>/dev/null'"));
            system(O("rm -f /data/local/tmp/kw_*.txt /data/local/tmp/kw_*.sh 2>/dev/null"));
            system(O("rm -f /sdcard/.kwclip*.txt 2>/dev/null"));
            printf(T_GRN "  [+] Selesai! Kembali ke menu...\n" T_RST);
            fflush(stdout);
            sleep(2);
            // Loop kembali ke menu (do-while akan ulang)
        } else if (choice == 4) {
            selectGameMenu(false);
        }
        // choice == 1: keluar dari loop → lanjut ke injeksi

    } while (choice != 1 && choice != 2);

    // ═══ LANJUT KE INJEKSI ═══
    printf(T_WHT "\n  [+] Memulai kernel... harap tunggu.\n\n" T_RST);
    fflush(stdout);
    sleep(1);

    screen_config();
    /* WriteLog("[+] Screen Config Done: %d x %d", displayInfo.width, displayInfo.height); */

    ::abs_ScreenX = (displayInfo.height > displayInfo.width ? displayInfo.height : displayInfo.width);
    ::abs_ScreenY = (displayInfo.height < displayInfo.width ? displayInfo.height : displayInfo.width);

    ::native_window_screen_x = (displayInfo.height > displayInfo.width ? displayInfo.height : displayInfo.width);
    ::native_window_screen_y = (displayInfo.height < displayInfo.width ? displayInfo.height : displayInfo.width);

    if (!initGUI_draw(native_window_screen_x, native_window_screen_y, false))
    {
        /* WriteLog("[-] initGUI_draw failed"); */
        return -1;
    }

    /* WriteLog("[+] GUI initialized"); */

    Touch_Init(displayInfo.width, displayInfo.height, displayInfo.orientation, true);
    /* WriteLog("[+] Touch (output) initialized"); */

    TouchScreenHandle();
    /* WriteLog("[+] Touch screen handler started"); */

    usleep(200000);
    {
        ImGuiIO& io_init = ImGui::GetIO();
        io_init.AddFocusEvent(true);
    }

    if (g_selectedGame == 1) {
        system(O("(am start -n com.dts.freefiremax/com.dts.freefireth.FFMainActivity > /dev/null 2>&1 || monkey -p com.dts.freefiremax -c android.intent.category.LAUNCHER 1 > /dev/null 2>&1) &"));
    } else {
        system(O("(am start -n com.dts.freefireth/com.dts.freefireth.FFMainActivity > /dev/null 2>&1 || monkey -p com.dts.freefireth -c android.intent.category.LAUNCHER 1 > /dev/null 2>&1) &"));
    }

    while(iMagee){
    drawBegin();
	Rantai();
    RenderMenu();
// there esp
        drawEnd();
        usleep(16000);
    }
    shutdown();
    Touch_Close();
    return 0;
}
