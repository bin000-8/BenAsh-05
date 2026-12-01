#include "../header/frame_encoder.h"
#include <stdexcept>

plFrame_encoder::plFrame_encoder(size_t width, size_t height, size_t fps) {
	this->width = width;
	this->height = height;
	this->fps = fps;
}

void plFrame_encoder::start(const std::string& output_file) {
	std::string command =
        "ffmpeg -y -hide_banner -loglevel warning "
        "-f rawvideo "
        "-pixel_format rgba "
        "-video_size " + std::to_string(width) + "x" +
                          std::to_string(height) + " "
        "-framerate " + std::to_string(fps) + " "
        "-i pipe:0 "
        "-vf vflip "
        "-c:v libx264 "
        "-preset veryfast "
        "-crf 23 "
        "-pix_fmt yuv420p "
        "\"" + output_file + "\"";
    #ifdef _WIN32
        ffmpeg = _popen(command.c_str(), "wb");
    #else
        ffmpeg = popen(command.c_str(), "w");
    #endif
}

void plFrame_encoder::write_frame(const std::vector<unsigned char>& pixels) {
    size_t written = fwrite(
        pixels.data(),
        1,
        pixels.size(),
        ffmpeg
    );
}

void plFrame_encoder::start_stream(const std::string& address, std::uint16_t port) {
    if (ffmpeg != nullptr) throw std::runtime_error("Encoder already running");
    std::string command =
        "ffmpeg -y -hide_banner -loglevel info -stats "
        "-f rawvideo "
        "-pixel_format rgba "
        "-video_size " + std::to_string(width) + "x" +
                          std::to_string(height) + " "
        "-framerate " + std::to_string(fps) + " "
        "-i pipe:0 "
        "-vf vflip "
        "-c:v libx264 "
        "-preset ultrafast "
        "-tune zerolatency "
        "-crf 23 "
        "-g " + std::to_string(fps) + " "
        "-pix_fmt yuv420p "
        "-x264-params repeat-headers=1 "
        "-an "
        "-f rtp "
        "-payload_type 96 "
        "-sdp_file stream.sdp "
        "\"rtp://" + address + ":" +
         std::to_string(port) + "?pkt_size=1200\"";
    #ifdef _WIN32
        ffmpeg = _popen(command.c_str(), "wb");
    #else
        ffmpeg = popen(command.c_str(), "w");
    #endif
    if (ffmpeg == nullptr) throw std::runtime_error("Failed to start FFmpeg");
}

void plFrame_encoder::finish() {
    if (ffmpeg == nullptr) return;
#ifdef _WIN32
    int result = _pclose(ffmpeg);
#else
    int result = pclose(ffmpeg);
#endif
    ffmpeg = nullptr;
}