#pragma once

#include "sound/fwd.h"

#include <atomic>
#include <miniaudio.h>

namespace nocturne::sound {

// A voice's way into the mixer: its sound as it is, and one channel more, the sound's middle at
// the gain it is sent to the reverb at.
class CSfxSend {
public:
    explicit CSfxSend(CSfxMixer &mixer);
    ~CSfxSend();
    CSfxSend(const CSfxSend &) = delete;
    CSfxSend &operator=(const CSfxSend &) = delete;
    CSfxSend(CSfxSend &&) = delete;
    CSfxSend &operator=(CSfxSend &&) = delete;

    void setGain(float gain);
    // What the voice plays into.
    [[nodiscard]] ma_node *getNode();

private:
    // miniaudio's part has to come first: it knows the node by it.
    struct SNode {
        ma_node_base base{};
        std::atomic<float> gain{0.0F};
    };

    static void process(ma_node *node, const float **inputs, ma_uint32 *input_frames,
                        float **outputs, ma_uint32 *output_frames);

    static const ma_node_vtable kVtable;

    SNode node_;
};

} // namespace nocturne::sound
