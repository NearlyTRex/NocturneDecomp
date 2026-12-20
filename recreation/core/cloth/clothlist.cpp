#include "core/cloth/clothlist.h"

#include "common/math/vector3f.h"
#include "core/actor/actorrenderowners.h"
#include "core/cloth/cloth.h"

#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace nocturne::core {

// nocedit 0x0043bf40
CClothList::CClothList(const engine::CDosIo &dosio, IKeyFramedModels &models)
    : dosio_(dosio), models_(models) {}

// dropped: reset, cloths_ deletes each piece it owns
// nocedit 0x0043bf80
CClothList::~CClothList() = default;

// The original allowed ten pieces; any number are loaded here.
// nocedit 0x0043bfa0
// bw1 0x00441cc0
// bw2 0x005b14a0
// bw3 0x0043f920
void CClothList::load() {
    cloths_.clear();
    for (const std::string &filename : filenames_) {
        cloths_.push_back(std::make_unique<CCloth>(dosio_, models_));
        cloths_.back()->load(filename);
    }
}

// The original allowed ten names; any number are kept here.
// nocedit 0x0043c0f0
void CClothList::add(std::string_view filename) {
    filenames_.emplace_back(filename);
}

// nocedit 0x0043c290
void CClothList::setup(const common::CVector3f &position, const common::CVector3f &euler,
                       CDeformableModelInstance *model_ptr) {
    for (const std::unique_ptr<CCloth> &cloth : cloths_) {
        cloth->setup(position, euler, model_ptr);
    }
}

// nocedit 0x0043c2d0
void CClothList::process(const common::CVector3f &position, const common::CVector3f &euler,
                         float delta_time, float floor_y, CDeformableModelInstance *model_ptr,
                         const common::CVector3f &wind) {
    for (const std::unique_ptr<CCloth> &cloth : cloths_) {
        cloth->process(position, euler, delta_time, floor_y, model_ptr, wind);
    }
}

void CClothList::follow(const common::CVector3f &position, const common::CVector3f &euler,
                        float delta_time, float floor_y, const common::CVector3f &wind) {
    for (const std::unique_ptr<CCloth> &cloth : cloths_) {
        cloth->follow(position, euler, delta_time, floor_y, wind);
    }
}

void CClothList::catchUp(CDeformableModelInstance *model_ptr) {
    for (const std::unique_ptr<CCloth> &cloth : cloths_) {
        cloth->catchUp(model_ptr);
    }
}

// On a body, each piece first keeps the body's colour where it is pinned, before any piece is
// drawn over the buffer it was lit in. The enhanced game's catch-up of cloth followed unseen
// (the decomp's NOCTURNE_AUTHENTIC_CLOTH) is CCharacter::renderCharacter's catchUp, just before.
// nocedit 0x0043c320
// bw1 0x00441ff0
// bw2 0x005b17d0
// bw3 0x0043fc50
void CClothList::render(const CDeformableModelInstance *model, const SActorRenderOwners &owners) {
    if (model != nullptr) {
        for (const std::unique_ptr<CCloth> &cloth : cloths_) {
            static_cast<void>(cloth->saveJoinedLight(*model, owners.renderer));
        }
    }
    for (const std::unique_ptr<CCloth> &cloth : cloths_) {
        cloth->render(model != nullptr, owners);
    }
}

std::span<const std::string> CClothList::getFilenames() const {
    return filenames_;
}

void CClothList::setFilenames(std::vector<std::string> filenames) {
    filenames_ = std::move(filenames);
}

std::span<const std::unique_ptr<CCloth>> CClothList::getCloths() const {
    return cloths_;
}

} // namespace nocturne::core
