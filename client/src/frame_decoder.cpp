#include "../header/frame_decoder.h"
#include <iostream>
#include <stdexcept>
#include <cerrno>

void plFrame_decoder::open(const std::string& sdp_file) {
    if (format_context != nullptr) {
        throw std::runtime_error("Decoder already open");
    }

    AVDictionary* options = nullptr;

    av_dict_set(
        &options,
        "protocol_whitelist",
        "file,udp,rtp",
        0
    );

    std::cout << "Opening stream..." << std::endl;

    int result = avformat_open_input(
        &format_context,
        sdp_file.c_str(),
        nullptr,
        &options
    );

    av_dict_free(&options);

    if (result < 0) {
        throw std::runtime_error("Could not open stream");
    }

    std::cout << "Stream opened!" << std::endl;

    if (avformat_find_stream_info(
        format_context,
        nullptr
    ) < 0) {
        throw std::runtime_error(
            "Could not find stream information"
        );
    }

    const AVCodec* decoder = nullptr;

    video_stream_index = av_find_best_stream(
        format_context,
        AVMEDIA_TYPE_VIDEO,
        -1,
        -1,
        &decoder,
        0
    );

    if (video_stream_index < 0) {
        throw std::runtime_error(
            "Could not find video stream"
        );
    }

    codec_context = avcodec_alloc_context3(decoder);

    if (!codec_context) {
        throw std::runtime_error(
            "Could not allocate codec context"
        );
    }

    result = avcodec_parameters_to_context(
        codec_context,
        format_context->streams[video_stream_index]->codecpar
    );

    if (result < 0) {
        throw std::runtime_error(
            "Could not copy codec parameters"
        );
    }

    if (avcodec_open2(
        codec_context,
        decoder,
        nullptr
    ) < 0) {
        throw std::runtime_error(
            "Could not initialize decoder"
        );
    }

    packet = av_packet_alloc();
    frame = av_frame_alloc();

    if (!packet || !frame) {
        throw std::runtime_error(
            "Could not allocate packet or frame"
        );
    }

    std::cout << "Decoder initialized!" << std::endl;
}

const AVFrame* plFrame_decoder::read_frame() {
    while (true) {
        // Check whether a decoded frame is available
        int result = avcodec_receive_frame(
            codec_context,
            frame
        );

        if (result == 0) {
            return frame;
        }

        if (result == AVERROR_EOF) {
            return nullptr;
        }

        if (result != AVERROR(EAGAIN)) {
            throw std::runtime_error(
                "Frame decoding failed"
            );
        }

        // Decoder needs more compressed data
        result = av_read_frame(
            format_context,
            packet
        );

        if (result == AVERROR_EOF) {
            return nullptr;
        }

        if (result < 0) {
            char error[AV_ERROR_MAX_STRING_SIZE];
            av_strerror(result, error, sizeof(error));

            throw std::runtime_error(error);
        }

        if (packet->stream_index != video_stream_index) {
            av_packet_unref(packet);
            continue;
        }

        result = avcodec_send_packet(
            codec_context,
            packet
        );

        av_packet_unref(packet);

        if (result < 0) {
            throw std::runtime_error(
                "Could not send packet to decoder"
            );
        }
    }
}

int plFrame_decoder::get_width() const {
    return codec_context->width;
}

int plFrame_decoder::get_height() const {
    return codec_context->height;
}

void plFrame_decoder::dispose() {
    av_packet_free(&packet);
    av_frame_free(&frame);

    avcodec_free_context(&codec_context);
    avformat_close_input(&format_context);

    video_stream_index = -1;
}

plFrame_decoder::~plFrame_decoder() {
    dispose();
}