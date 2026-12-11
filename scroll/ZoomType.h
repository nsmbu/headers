#pragma once

enum ZoomType
{
    cZoomType_Normal = 0,
    cZoomType_TrackY,
    cZoomType_ExpandY,
    cZoomType_Static,
    cZoomType_Static_TrackY,
    cZoomType_5,
    cZoomType_TrackX,
    cZoomType_ExpandX
};
static_assert(sizeof(ZoomType) == 0x4, "ZoomType size mismatch");
