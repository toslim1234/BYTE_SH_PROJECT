#include "读取.h"
#include "Android_touch/touch.h"

int style_idx2 = 2;
int aimCount = 0;
float NumIo[50];
bool DrawIo[50];
string SaveDir;
FILE *numSave = nullptr;
float inttouchx = 300;
float inttouchy = 500;

unsigned long libbase,il2cpp, Gname, Uworld, Arrayaddr, Matrix, oneself, Objaddr, ye, xu, Object, weapon,
	handheld, Mesh, human, Bone, Uleve,unity_bss,il2cpp_bss;

void 绘制加粗文本(float size, float x, float y, ImColor color, ImColor color1, const char* str)
{
    ImGui::GetBackgroundDrawList()->AddText(NULL, size, ImVec2(x-0.1, y-0.1), color1, str);
    ImGui::GetBackgroundDrawList()->AddText(NULL, size, ImVec2(x+0.1, y+0.1), color1, str);
    ImGui::GetBackgroundDrawList()->AddText(NULL, size, ImVec2(x, y), color, str);
}
void 绘制字体描边(float size,int x, int y, ImVec4 color, const char* str)
{
    ImGui::GetBackgroundDrawList()->AddText(NULL, size,ImVec2(x + 1, y), ImGui::ColorConvertFloat4ToU32(ImVec4(0.0f, 0.0f, 0.0f, 1.0f)), str);
    ImGui::GetBackgroundDrawList()->AddText(NULL, size,ImVec2(x - 0.1, y), ImGui::ColorConvertFloat4ToU32(ImVec4(0.0f, 0.0f, 0.0f, 1.0f)), str);
    ImGui::GetBackgroundDrawList()->AddText(NULL, size,ImVec2(x, y + 1), ImGui::ColorConvertFloat4ToU32(ImVec4(0.0f, 0.0f, 0.0f, 1.0f)), str);
    ImGui::GetBackgroundDrawList()->AddText(NULL, size,ImVec2(x, y - 1), ImGui::ColorConvertFloat4ToU32(ImVec4(0.0f, 0.0f, 0.0f, 1.0f)), str);
    ImGui::GetBackgroundDrawList()->AddText(NULL, size,ImVec2(x, y), ImGui::ColorConvertFloat4ToU32(color), str);
}






float right1;
float x1;
float top;
float bottom;
float left;
float right;
float X,Y,W;
float pmjl;


// 杂项
long int libbase1;
char PlayerName[100]; 
int PlayerCount;
float zm_x,zm_y;
int AimObjCount = 0;
int WorldDistance;
int AimCount = 0;
int MaxPlayerCount = 0;
int ToReticleDistance;
int Gmin= -1;
int Myteam;
int Firing,Aiming;
int wz;
int team;
