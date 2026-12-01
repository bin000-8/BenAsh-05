#ifndef FRAME_DECODER_H
#define FRAME_DECODER_H
#include <string>

extern "C" {
    #include <libavformat/avformat.h>
    #include <libavcodec/avcodec.h>
    #include <libavutil/avutil.h>
}

struct plFrame_decoder {
    plFrame_decoder() = default;
    ~plFrame_decoder();

    void open(const std::string& sdp_file);
    const AVFrame* read_frame();
    void dispose();
    int get_width() const;
    int get_height() const;

    AVFormatContext* format_context = nullptr;
    AVCodecContext* codec_context = nullptr;

    AVPacket* packet = nullptr;
    AVFrame* frame = nullptr;

    int video_stream_index = -1;
};
#endif