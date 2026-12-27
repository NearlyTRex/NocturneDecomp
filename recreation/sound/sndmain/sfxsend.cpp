#include "sound/sndmain/sfxsend.h"

#include "sound/sndmain/sfxmixer.h"

#include <algorithm>
#include <cstddef>
#include <numeric>
#include <span>

namespace nocturne::sound {

const ma_node_vtable CSfxSend::kVtable{.onProcess = &CSfxSend::process,
                                       .onGetRequiredInputFrameCount = nullptr,
                                       .inputBusCount = 1,
                                       .outputBusCount = 1,
                                       .flags = 0};

// Only a lack of memory keeps miniaudio from making a node or joining two.
CSfxSend::CSfxSend(CSfxMixer &mixer) {
    ma_engine &engine = mixer.getEngine();
    const auto channels = static_cast<ma_uint32>(mixer.getChannelCount());
    const ma_uint32 mixed_channels = channels + 1;
    ma_node_config config = ma_node_config_init();
    config.vtable = &kVtable;
    config.pInputChannels = &channels;
    config.pOutputChannels = &mixed_channels;
    ma_node_init(ma_engine_get_node_graph(&engine), &config, nullptr, &node_);
    ma_node_attach_output_bus(&node_, 0, ma_engine_get_endpoint(&engine), 0);
}

CSfxSend::~CSfxSend() {
    ma_node_uninit(&node_, nullptr);
}

void CSfxSend::setGain(float gain) {
    node_.gain = gain;
}

ma_node *CSfxSend::getNode() {
    return &node_;
}

// On the audio device's thread. The counts are left at the frames there were for both.
void CSfxSend::process(ma_node *node, const float **inputs, ma_uint32 *input_frames,
                       float **outputs, ma_uint32 *output_frames) {
    const std::size_t channels = ma_node_get_input_channels(node, 0);
    const ma_uint32 frame_count = std::min(*input_frames, *output_frames);
    *input_frames = frame_count;
    *output_frames = frame_count;
    const float gain = static_cast<SNode *>(node)->gain / static_cast<float>(channels);
    std::span<const float> input(*inputs, frame_count * channels);
    std::span<float> output(*outputs, frame_count * (channels + 1));
    while (!input.empty()) {
        const std::span<const float> frame = input.first(channels);
        std::ranges::copy(frame, output.begin());
        output[channels] = std::accumulate(frame.begin(), frame.end(), 0.0F) * gain;
        input = input.subspan(channels);
        output = output.subspan(channels + 1);
    }
}

} // namespace nocturne::sound
