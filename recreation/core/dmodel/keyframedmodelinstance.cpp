#include "core/dmodel/keyframedmodelinstance.h"

#include "common/error/error.h"
#include "core/dmodel/keyframedmodel.h"
#include "core/dmodel/keyframedmodels.h"
#include "core/skeleton/partvisibility.h"

#include <cmath>
#include <cstddef>
#include <format>
#include <string>
#include <string_view>

namespace nocturne::core {

// nocedit 0x00478ce0
CKeyFramedModelInstance::CKeyFramedModelInstance(IKeyFramedModels &models) : models_(models) {
    init();
}

// nocedit 0x00478d00
void CKeyFramedModelInstance::init() {
    part_visibility_.fill(EPartVisibility::kShown);
}

// deferred: its hidden parts left out of the draw, with the writers of its part flags,
//   CVehicle::archive and CLightActor
// nocedit 0x00478d20
void CKeyFramedModelInstance::prepareForRendering(float animation_frame, int render_flags,
                                                  engine::CDemonRenderer &renderer,
                                                  CDemonSet &set) {
    getModelPtr().prepareForRender(static_cast<int>(std::nearbyint(animation_frame)), render_flags,
                                   renderer, set);
}

// nocedit 0x00478d60
CKeyFramedModel &CKeyFramedModelInstance::preCache() {
    model_ptr_ = &models_.loadModel(model_name_);
    return *model_ptr_;
}

// nocedit 0x00478d80
CKeyFramedModel &CKeyFramedModelInstance::getModelPtr() {
    if (model_ptr_ == nullptr) {
        common::displayErrorAndQuit(
            std::format("Tried to do something with model {}, but modelPtr not set.  "
                        "(CKeyFramedModelInstance::preCache not called.",
                        model_name_));
    }
    return *model_ptr_;
}

// nocedit 0x00478dd0
void CKeyFramedModelInstance::setModelName(std::string_view filename) {
    model_name_ = filename;
    model_ptr_ = nullptr;
    init();
}

const std::string &CKeyFramedModelInstance::getModelName() const {
    return model_name_;
}

EPartVisibility CKeyFramedModelInstance::getPartVisibility(std::size_t part) const {
    return part_visibility_.at(part);
}

bool CKeyFramedModelInstance::isModelFound() const {
    return model_ptr_ != nullptr;
}

} // namespace nocturne::core
