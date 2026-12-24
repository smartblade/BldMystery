%module BBLibc
%{
#include "BBLibc/BBLibc.h"
#include "BBLibc/BitMap24.h"
#include "BBLibc/Config.h"
#include "BBLibc/OpenedFilesFuncs.h"
#include "BBLibc/Resource.h"
#include "BBLibc/ResourceManager.h"

// l_output_helper of typemaps.i of SWIG 1.1p5 doesn't use its variable o3
#pragma warning(disable: 4101)
%}

%include typemaps.i

%typemap(python,in) PyObject *func {
    if (PyCallable_Check($source))
        $target = $source;
    else
        $target = NULL;
}

int GetnOpenedInputFiles();
int GetnOpenInputFiles();
void ResetnOpenedInputFiles();
int SetOnOpenInputFileFunc(PyObject *func);
void RemoveOnOpenInputFileFunc();

%include "../ResourceFuncs.h"

char *GetCurrentLanguage();
char *GetConfigDirectory();
%include "../ResourceManagerFuncs.h"

class B_BitMap24
{
public:
    B_BitMap24(int width = 0, int height = 0);
    ~B_BitMap24();
    void GetDimension(int &OUTPUT, int &OUTPUT);
    %addmethods {
        long GetData()
        {
            if (self)
                return (long)self->GetBits();
            return 0;
        }
    }
    void Clear();
    int SaveToBMP(char *file);
    int ReadFromBMP(char *file);
    int SaveToJPEG(char *file, int quality = 50);
    int ReadFromJPEG(char *file);
    int ReadFromFile(char *file);
    int SaveToFile(char *file, int quality = 50);
    void ChangeRGBOrder();
};

class B_ResourceManager
{
public:
    int NResources(int type);
    char *GetResourceName(int type, int index);
    char *GetResourceFile(int type, int index);
    int IsResourceLoaded(int type, int index);
    int SaveResource(int type, int index, char *file);
    int LoadResourceToMemory(int type, char *file);
    int GetnFiles();
    char *GetFile(int index);
};
