// Motion Squared UI branding. Presentation only; no serialized simulation data.
#pragma once
#include "c4d.h"
#include "customgui_bitmapbutton.h"
#include "description/OceanDescription.h"

namespace OceanBranding
{
using namespace cinema;
inline Bool Describe(Description* description)
{
    BaseContainer bc = GetCustomDataTypeDefault(CUSTOMDATATYPE_BITMAPBUTTON);
    bc.SetString(DESC_NAME, ""_s);
    bc.SetInt32(DESC_CUSTOMGUI, CUSTOMGUI_BITMAPBUTTON);
    bc.SetInt32(DESC_ANIMATE, DESC_ANIMATE_OFF);
    bc.SetBool(DESC_SCALEH, false);
    bc.SetBool(DESC_ALIGNLEFT, true);
    bc.SetBool(DESC_FITH, false);
    bc.SetBool(BITMAPBUTTON_BUTTON, false);
    bc.SetBool(BITMAPBUTTON_NOBORDERDRAW, true);
    bc.SetBool(BITMAPBUTTON_NO_COLOR_INFO, true);
    bc.SetBool(BITMAPBUTTON_IGNORE_BITMAP_WIDTH, true);
    bc.SetBool(BITMAPBUTTON_IGNORE_BITMAP_HEIGHT, true);
    // Keep the 3:1 artwork compact regardless of the Attribute Manager width.
    bc.SetInt32(BITMAPBUTTON_FORCE_SIZE, 144);
    bc.SetInt32(BITMAPBUTTON_FORCE_SIZE_Y, 48);
    return description->SetParameter(ConstDescID(DescLevel(OD_BRAND_BANNER, CUSTOMDATATYPE_BITMAPBUTTON, 0)),
        bc, ConstDescIDLevel(OD_OCEAN_DESCRIPTION));
}
inline Bool Get(const GeListNode* node, const DescID& id, GeData& data, DESCFLAGS_GET& flags)
{
    if (id[0].id != OD_BRAND_BANNER) return false;
    BitmapButtonStruct button(static_cast<BaseList2D*>(const_cast<GeListNode*>(node)), id, 0);
    data.SetCustomDataType(button);
    flags |= DESCFLAGS_GET::PARAM_GET;
    return true;
}
inline Bool Message(Int32 type, void* data)
{
    if (type != MSG_DESCRIPTION_GETBITMAP || !data) return false;
    auto* message = static_cast<DescriptionGetBitmap*>(data);
    if (message->_descId[0].id != OD_BRAND_BANNER) return false;
    BaseBitmap* bitmap = BaseBitmap::Alloc();
    if (!bitmap) return false;
    if (bitmap->Init(GeGetPluginPath() + "res"_s + "motion-squared-banner.png"_s) != IMAGERESULT::OK)
    {
        BaseBitmap::Free(bitmap);
        return false;
    }
    message->_bmp = bitmap; // Cinema 4D owns and frees the returned image.
    return true;
}
}
