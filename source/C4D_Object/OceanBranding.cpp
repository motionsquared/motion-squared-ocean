#include "main.h"
#include "c4d_customguidata.h"
#include "customgui_base.h"
#include "maxon/utilities/apibasemath.h"

#include <algorithm>

namespace
{
#if MAXON_API_ABI_VERSION >= 2025000
using namespace cinema;
#endif

constexpr Int32 BannerHeight = 48;
constexpr Int32 BannerAreaId = 1000;

class BannerArea final : public GeUserArea
{
public:
    BannerArea()
    {
        if (_background && _background->Init(GeGetPluginPath() + "res"_s + "motion-squared-banner.jpg"_s) != IMAGERESULT::OK)
            BaseBitmap::Free(_background);
    }

    ~BannerArea() override
    {
        BaseBitmap::Free(_background);
    }

    Bool GetMinSize(Int32& width, Int32& height) override
    {
        width = 0;
        height = BannerHeight;
        return true;
    }

    void DrawMsg(Int32 x1, Int32 y1, Int32 x2, Int32 y2, const BaseContainer& message) override
    {
        const Int32 width = GetWidth();
        const Int32 height = std::min(GetHeight(), BannerHeight);
        if (width <= 0 || height <= 0)
            return;

        OffScreenOn();
        if (_background)
        {
            const Int32 imageWidth = _background->GetBw();
            const Int32 imageHeight = _background->GetBh();
            const Float scale = std::max(Float(width) / imageWidth, Float(height) / imageHeight);
            const Int32 cropWidth = maxon::ClampValue(Int32(width / scale), 1, imageWidth);
            const Int32 cropHeight = maxon::ClampValue(Int32(height / scale), 1, imageHeight);
            const Int32 cropLeft = (imageWidth - cropWidth) / 2;
            // Keep the visor and horizon in the crop as the panel widens.
            const Int32 cropTop = maxon::ClampValue(Int32(imageHeight * 0.42) - cropHeight / 2, 0, imageHeight - cropHeight);
            DrawBitmap(_background, 0, 0, width, height, cropLeft, cropTop, cropWidth, cropHeight, BMP_NORMALSCALED);
        }

        DrawSetPen(Vector(0.04, 0.03, 0.07));
        DrawSetOpacity(_background ? 0.55 : 1.0);
        DrawRectangle(0, 0, width - 1, height - 1);
        DrawSetOpacity(1.0);

        DrawSetFont(FONT_BIG_BOLD);
        DrawSetTextCol(Vector(1.0), COLOR_TRANS);
        const Int32 padding = 12;
        const Int32 lineHeight = DrawGetFontHeight();
#if MAXON_API_ABI_VERSION == 25004
        const String title = "Hot4D R25 Legacy - by M2"_s;
        const String firstLine = "Hot4D R25"_s;
#elif MAXON_API_ABI_VERSION < 2026000
        const String title = "Hot4D Legacy - by M2"_s;
        const String firstLine = "Hot4D"_s;
#else
        const String title = "Hot4D 2026 Plus Legacy - by M2"_s;
        const String firstLine = "Hot4D 2026 Plus"_s;
#endif
        if (DrawGetTextWidth(title) + 2 * padding <= width)
        {
            DrawText(title, padding, (height - lineHeight) / 2);
        }
        else
        {
            const Int32 top = (height - 2 * lineHeight) / 2;
            DrawText(firstLine, padding, top);
            DrawText("Legacy - by M2"_s, padding, top + lineHeight);
        }
    }

private:
    BaseBitmap* _background = BaseBitmap::Alloc();
};

class BannerGui final : public iCustomGui
{
    INSTANCEOF(BannerGui, iCustomGui)

public:
    BannerGui(const BaseContainer& settings, CUSTOMGUIPLUGIN* plugin)
        : iCustomGui(settings, plugin) {}

    Bool CreateLayout() override
    {
        auto* area = AddUserArea(BannerAreaId, BFH_SCALEFIT | BFV_TOP, 0, BannerHeight);
        return area && AttachUserArea(_banner, area) && SUPER::CreateLayout();
    }

    Bool SetData(const TriState<GeData>& data) override { return true; }
    TriState<GeData> GetData() override { return {}; }

private:
    BannerArea _banner;
};

class BannerGuiData final : public CustomGuiData
{
public:
    Int32 GetId() override { return MS_OCEAN_BANNER_GUI_ID; }
    const Char* GetResourceSym() override { return "HOT4DBANNER"; }
    CustomProperty* GetProperties() override { return nullptr; }

    Int32 GetResourceDataType(Int32*& table) override
    {
        static Int32 types[] = { DTYPE_STRING };
        table = types;
        return 1;
    }

    CDialog* Alloc(const BaseContainer& settings) override
    {
        iferr (BannerGui* gui = NewObj(BannerGui, settings, GetPlugin()))
            return nullptr;
        CDialog* dialog = gui->Get();
        if (!dialog)
            DeleteObj(gui);
        return dialog;
    }

    void Free(CDialog* dialog, void* userdata) override
    {
        auto* gui = static_cast<BannerGui*>(userdata);
        DeleteObj(gui);
    }
};
}

maxon::Bool RegisterOceanBanner()
{
#if MAXON_API_ABI_VERSION >= 2025000
    using namespace cinema;
#endif
    static BaseCustomGuiLib library;
    FillBaseCustomGui(library);
    if (!InstallLibrary(MS_OCEAN_BANNER_GUI_ID, &library, 1000, sizeof(library)))
        return false;
    return RegisterCustomGuiPlugin("HOT4D Banner"_s, 0, NewObjClear(BannerGuiData));
}
