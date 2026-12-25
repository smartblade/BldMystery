#pragma once

#include <AnalyticGeometry/Plane.h>
#include <BBLibc/Color.h>

class B_IDataFile;

class B_LightSource
{
public:
    char unknownFields[0x014];
    B_Color color;
    float intensity;
    float precision;
    float unknown24;
};

B_IDataFile &operator >>(B_IDataFile &file, B_LightSource &light);
B_ODataFile &operator <<(B_ODataFile &file, B_LightSource &light);


class B_DirectedLightSource : public B_LightSource
{
public:
    B_Plane plane;
    float fUnknown;
    B_Plane unknownPlane;
};

B_IDataFile &operator >>(B_IDataFile &file, B_DirectedLightSource &light);
B_ODataFile &operator <<(B_ODataFile &file, B_DirectedLightSource &light);


class B_AmbientLight : public B_DirectedLightSource
{
};

B_IDataFile &operator >>(B_IDataFile &file, B_AmbientLight &ambient);
B_ODataFile &operator <<(B_ODataFile &file, B_AmbientLight &ambient);


class B_FlatLight : public B_DirectedLightSource
{
public:
    B_Vector direction;
    B_Vector unknownVector;
    char unknownFields[0x004];
};

B_IDataFile &operator >>(B_IDataFile &file, B_FlatLight &flat);
B_ODataFile &operator <<(B_ODataFile &file, B_FlatLight &flat);
