#pragma once

#define B_CID_OBJDSCR                  1
#define B_CID_BITMAP                   2
#define B_CID_BMP                      3
#define B_CID_ALPHABMP                 4
#define B_CID_AUTO_OBJDSCR             5

int ReadBOD(const char *file);
int LoadBOD(const char *file);
int ReadAutoBOD(const char *file);
int ReadMMP(const char *file);
int SaveBODData(const char *file);
int LoadBODData(const char *file);
int SaveAutoBODData(const char *file);
int LoadAutoBODData(const char *file);
int LoadResourceToMemory(int type, const char *file);
