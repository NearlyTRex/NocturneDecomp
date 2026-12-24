#pragma once

#include "core/fwd.h"
#include "core/skeleton/partvisibility.h"
#include "engine/fwd.h"

#include <array>
#include <cstddef>
#include <string>
#include <string_view>

namespace nocturne::core {

// An actor's use of a keyframed model: which model, loaded when first wanted, and which of its
// parts show.
class CKeyFramedModelInstance {
public:
    // The most parts a model can have.
    static constexpr std::size_t kMaxParts = 30;
    // Render flags that draw the model with the flags it was loaded with.
    static constexpr int kModelsOwnFlags = -1;

    // Its model is found among the models given.
    explicit CKeyFramedModelInstance(IKeyFramedModels &models);

    // Draws its model at the frame nearest the animation's.
    void prepareForRendering(float animation_frame, int render_flags,
                             engine::CDemonRenderer &renderer, CDemonSet &set);
    // Finds the model named, loading it the first time.
    CKeyFramedModel &preCache();
    // Fatal before preCache.
    CKeyFramedModel &getModelPtr();
    // Names the model, from the models folder, lets go of the one found and shows every part.
    void setModelName(std::string_view filename);

    [[nodiscard]] const std::string &getModelName() const;
    [[nodiscard]] EPartVisibility getPartVisibility(std::size_t part) const;
    // Whether preCache has found the model since it was named.
    [[nodiscard]] bool isModelFound() const;

private:
    void init();

    IKeyFramedModels &models_;
    std::string model_name_;
    CKeyFramedModel *model_ptr_ = nullptr;
    std::array<EPartVisibility, kMaxParts> part_visibility_{};
};

} // namespace nocturne::core
