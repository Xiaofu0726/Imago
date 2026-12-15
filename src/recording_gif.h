#pragma once
#include "recording.h"
#include "recording_common.h"
#include <wincodec.h>
#include <cstdint>
#include <string>

namespace imago::recording {
class GifWriter {
public:
    GifWriter(const RecordingOptions& options, const std::wstring& path);
    ~GifWriter() = default;
    void WriteFrame(const std::uint8_t* bgra, int width, int height, int stride, int delayCentiseconds);
    void Finish();
private:
    int colors_{256};
    bool finished_{};
    ComPtr<IWICImagingFactory> factory_;
    ComPtr<IWICStream> stream_;
    ComPtr<IWICBitmapEncoder> encoder_;
};
}
