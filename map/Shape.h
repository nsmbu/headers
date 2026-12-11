#pragma once

class Shape
{
public:
    enum Type
    {
        cType_TriangleInvisible = 0,
        cType_TriangleVisible   = 1,
        cType_QuadInvisible     = 2,
        cType_QuadVisible       = 3,

        cType_Num
    };
};
