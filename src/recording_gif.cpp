#include "recording_gif.h"
#include <algorithm>
#include <array>

namespace imago::recording {
GifWriter::GifWriter(const RecordingOptions& options, const std::wstring& path)
    : colors_(std::clamp(options.gifColors, 16, 256)) {
    Check(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&factory_)),
          L"无法初始化 Windows 图像编码组件。");
    Check(factory_->CreateStream(&stream_), L"无法创建 GIF 输出流。");
    Check(stream_->InitializeFromFilename(path.c_str(), GENERIC_WRITE), L"无法创建 GIF 文件，请检查磁盘空间和权限。");
    Check(factory_->CreateEncoder(GUID_ContainerFormatGif, nullptr, &encoder_), L"无法创建 GIF 编码器。");
    Check(encoder_->Initialize(stream_.Get(), WICBitmapEncoderNoCache), L"无法初始化 GIF 编码器。");

    if (options.gifLoop) {
        ComPtr<IWICMetadataQueryWriter> metadata;
        if (SUCCEEDED(encoder_->GetMetadataQueryWriter(&metadata)) && metadata) {
            PROPVARIANT appExt;
            PropVariantInit(&appExt);
            static char netscape[11] = {'N','E','T','S','C','A','P','E','2','.','0'};
            appExt.vt = VT_UI1 | VT_VECTOR;
            appExt.caub.cElems = sizeof(netscape);
            appExt.caub.pElems = reinterpret_cast<BYTE*>(netscape);
            metadata->SetMetadataByName(L"/appext/application", &appExt);

            PROPVARIANT data;
            PropVariantInit(&data);
            static BYTE loopData[5] = {3, 1, 0, 0, 0};
            data.vt = VT_UI1 | VT_VECTOR;
            data.caub.cElems = sizeof(loopData);
            data.caub.pElems = loopData;
            metadata->SetMetadataByName(L"/appext/data", &data);
        }
    }
}

void GifWriter::WriteFrame(const std::uint8_t* bgra, int width, int height, int stride, int delayCentiseconds) {
    if (finished_ || !bgra || width <= 0 || height <= 0) return;
    ComPtr<IWICBitmap> bitmap;
    Check(factory_->CreateBitmapFromMemory(
              static_cast<UINT>(width), static_cast<UINT>(height),
              GUID_WICPixelFormat32bppBGRA, static_cast<UINT>(stride),
              static_cast<UINT>(stride * height), const_cast<BYTE*>(bgra), &bitmap),
          L"无法创建 GIF 帧位图。");

    ComPtr<IWICPalette> palette;
    Check(factory_->CreatePalette(&palette), L"无法创建 GIF 调色板。");
    Check(palette->InitializeFromBitmap(bitmap.Get(), static_cast<UINT>(colors_), FALSE),
          L"无法量化 GIF 帧颜色。");

    ComPtr<IWICFormatConverter> converter;
    Check(factory_->CreateFormatConverter(&converter), L"无法创建 GIF 像素转换器。");
    Check(converter->Initialize(bitmap.Get(), GUID_WICPixelFormat8bppIndexed,
                                WICBitmapDitherTypeErrorDiffusion, palette.Get(), 0.0,
                                WICBitmapPaletteTypeCustom),
          L"无法转换 GIF 帧像素格式。");

    ComPtr<IWICBitmapFrameEncode> frame;
    ComPtr<IPropertyBag2> props;
    Check(encoder_->CreateNewFrame(&frame, &props), L"无法创建 GIF 帧。");
    Check(frame->Initialize(props.Get()), L"无法初始化 GIF 帧。");
    Check(frame->SetSize(static_cast<UINT>(width), static_cast<UINT>(height)), L"无法设置 GIF 帧尺寸。");
    WICPixelFormatGUID pixelFormat = GUID_WICPixelFormat8bppIndexed;
    Check(frame->SetPixelFormat(&pixelFormat), L"无法设置 GIF 帧像素格式。");
    Check(frame->SetPalette(palette.Get()), L"无法设置 GIF 帧调色板。");

    ComPtr<IWICMetadataQueryWriter> frameMeta;
    if (SUCCEEDED(frame->GetMetadataQueryWriter(&frameMeta)) && frameMeta) {
        PROPVARIANT delay;
        PropVariantInit(&delay);
        delay.vt = VT_UI2;
        delay.uiVal = static_cast<USHORT>(std::clamp(delayCentiseconds, 2, 65535));
        frameMeta->SetMetadataByName(L"/grctlext/Delay", &delay);

        PROPVARIANT disposal;
        PropVariantInit(&disposal);
        disposal.vt = VT_UI1;
        disposal.bVal = 1; // Do not dispose
        frameMeta->SetMetadataByName(L"/grctlext/Disposal", &disposal);
    }

    Check(frame->WriteSource(converter.Get(), nullptr), L"无法写入 GIF 帧数据。");
    Check(frame->Commit(), L"无法提交 GIF 帧。");
}

void GifWriter::Finish() {
    if (finished_) return;
    finished_ = true;
    if (encoder_) Check(encoder_->Commit(), L"无法完成 GIF 文件写入。");
}
}
