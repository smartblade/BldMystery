#include "ParticleGType.h"
#include "IDataFile.h"
#include "Name.h"
#include "ODataFile.h"
#include "RDataLight.h"
#include "RDataTriangle.h"
#include <Raster/RasterDevice.h>


#ifndef BLD_NATIVE

#ifdef __cplusplus
extern "C" {
#endif

int gbl_loading_packed;

#ifdef __cplusplus
}
#endif

#endif


/*
* Module:                 BBLibc.dll
* Entry point:            0x10040CB0
* VC++ mangling:          ??0B_RDataLight@@QAE@XZ
*/
#ifndef BLD_NATIVE
B_RDataLight::B_RDataLight()
{
}
#endif

/*
* Module:                 BBLibc.dll
* Entry point:            0x10040CBE
* VC++ mangling:          ??0B_RDataLight@@QAE@MMMM@Z
*/
#ifndef BLD_NATIVE
B_RDataLight::B_RDataLight(float a, float b, float c, float d)
{
}
#endif

/*
* Module:                 BBLibc.dll
* Entry point:            0x10040CE6
* VC++ mangling:          ?Interp@B_RDataLight@@QAEXNAAV1@N0@Z
*/
#ifndef BLD_NATIVE
void B_RDataLight::Interp(
    double t,
    B_RDataLight &start,
    double u,
    B_RDataLight &end
)
{
}
#endif

/*
* Module:                 BBLibc.dll
* Entry point:            0x10040D58
* VC++ mangling:          ??5@YAAAVB_IDataFile@@AAV0@AAVB_MeshTriangleData@@@Z
*/

B_IDataFile &operator >>(B_IDataFile &file, B_MeshTriangleData &data)
{
    B_Name bmpName;
    file >> bmpName;
    if (B_3D_raster_device != nullptr)
    {
        data.bmpHandle = B_3D_raster_device->BmpHandle(bmpName);
    }
    else
    {
        data.bmpHandle = -1;
    }
    file >>
        data.u[0] >>
        data.u[1] >>
        data.u[2] >>
        data.v[0] >>
        data.v[1] >>
        data.v[2];
    if (gbl_loading_packed == 0)
    {
        data.v[0] *= -1.0;
        data.v[1] *= -1.0;
        data.v[2] *= -1.0;
    }
    return file;
}


/*
* Module:                 BBLibc.dll
* Entry point:            0x10040E61
* VC++ mangling:          ??6@YAAAVB_ODataFile@@AAV0@ABVB_MeshTriangleData@@@Z
*/

B_ODataFile &operator <<(B_ODataFile &file, const B_MeshTriangleData &data)
{
    const char *bmpName = B_3D_raster_device->BmpName(data.bmpHandle);
    if (bmpName != nullptr)
    {
        file << B_Name(bmpName);
    }
    else
    {
        file << B_Name("");
    }
    file <<
        data.u[0] <<
        data.u[1] <<
        data.u[2] <<
        data.v[0] <<
        data.v[1] <<
        data.v[2];
    return file;
}


/*
* Module:                 BBLibc.dll
* Entry point:            0x10040F39
* VC++ mangling:          ??0B_RItem@@QAE@K@Z
*/

B_RItem::B_RItem(unsigned long type)
:
    type(type)
{
}


/*
* Module:                 BBLibc.dll
* Entry point:            0x10040F51
* VC++ mangling:          ??0B_RDataTriangle@@QAE@XZ
*/

B_RDataTriangle::B_RDataTriangle()
:
    B_RItem(B_RITEM_TYPE_TRIANGLE)
{
}


/*
* Module:                 BBLibc.dll
* Entry point:            0x10040F69
* VC++ mangling:          ??0B_ParticleGType@@QAE@ABVB_Name@@0KI@Z
*/
#ifndef BLD_NATIVE
B_ParticleGType::B_ParticleGType(
    const B_Name &new_type,
    const B_Name &parent_type,
    unsigned long operation_type,
    unsigned int duration
)
:
    B_NamedObj(new_type),
    duration(duration),
    bmpHandle(-1),
    operation_type(operation_type)
{
}
#endif

/*
* Module:                 BBLibc.dll
* Entry point:            0x1004118F
* VC++ mangling:          ??1B_ParticleGType@@UAE@XZ
*/
#ifndef BLD_NATIVE
B_ParticleGType::~B_ParticleGType()
{
    bmpHandle = 0;
}
#endif

/*
* Module:                 BBLibc.dll
* Entry point:            0x1004122B
* VC++ mangling:          ??5@YAAAVB_IDataFile@@AAV0@AAVB_ParticleGType@@@Z
*/
#ifndef BLD_NATIVE
B_IDataFile &operator >>(B_IDataFile &file, B_ParticleGType &particleType)
{
    return file;
}
#endif

/*
* Module:                 BBLibc.dll
* Entry point:            0x100413EE
* VC++ mangling:          ??6@YAAAVB_ODataFile@@AAV0@ABVB_ParticleGType@@@Z
*/
#ifndef BLD_NATIVE
B_ODataFile &operator <<(B_ODataFile &file, const B_ParticleGType &particleType)
{
    file.Write(&particleType, sizeof(B_ParticleGType));
    return file;
}
#endif
