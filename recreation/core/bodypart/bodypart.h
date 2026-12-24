#pragma once

#include "common/fwd.h"
#include "common/math/vector3f.h"
#include "common/math/vector3i.h"
#include "core/actor/demonactor.h"
#include "core/bodypart/bodypartattachments.h"
#include "core/bodypart/bodypartbackground.h"
#include "core/box/boundingbox3d.h"
#include "core/box/box.h"
#include "core/fwd.h"
#include "core/gore/bloodtype.h"
#include "platform/mrglprimitivequad.h"
#include "platform/mrgltexturebasic.h"

#include <cstddef>
#include <memory>
#include <span>
#include <string_view>
#include <vector>

namespace nocturne::core {

// What a blow takes off a character: the parts' triangles on their own, which fall, bleed, harm
// what they hit and can be picked up, with the stakes that stuck in them and the fires on them.
class CBodyPart : public CDemonActor {
public:
    static const CDemonActorType kType;
    static constexpr std::size_t kMaxTextures = 10;
    static constexpr std::size_t kMaxAttachedModels = 3;
    static constexpr std::size_t kMaxFires = 2;

    explicit CBodyPart(CActor &classes);
    ~CBodyPart() override;
    CBodyPart(const CBodyPart &) = delete;
    CBodyPart &operator=(const CBodyPart &) = delete;
    CBodyPart(CBodyPart &&) = delete;
    CBodyPart &operator=(CBodyPart &&) = delete;

    void setup() override;
    void process(float delta_time) override;
    int renderOpaque(const SActorRenderOwners &owners) override;
    int renderTransparent(const SActorRenderOwners &owners) override;
    void renderBackground(int layer_flag, const SActorRenderOwners &owners) override;
    CBoundingBox3D *getBoundingBox(CBoundingBox3D *out_box) override;
    ECollisionType getCollisionType(SCollisionInfo *collision_info) override;
    int getAllowedMeleeAttackTypes() override;
    void fillAttackDamageInfo(int attack_flags, SDamageInfo *out_damage_info,
                              CDemonActor *victim) override;
    int canPickup(CDemonActor *picker) override;
    void pickup(CDemonActor *carrier) override;
    void onDropped(common::CVector3f *drop_velocity) override;
    CDemonActor *getCarrier() override;
    [[nodiscard]] const CDemonActorType &getActorType() const override;
    void archive(CActorArchive &actor_archive) override;

    // Its geometry, in 24.8 about the character it comes off until finalizeGeometry. The index
    // the vertex takes.
    int addVertex(const common::CVector3i &vertex);
    // Of three corners among its vertices, by the index addTexture gave.
    void addFace(const platform::SMRGLPrimitiveQuad &face, int texture_index);
    // The texture's index, ignoring case, taken on if it is new; more than ten is fatal.
    int addTexture(std::string_view texture_name);
    // A model stuck in it, a stake; no more than three, any others being left out.
    void addAttachedModel(std::string_view model_name, const common::CVector3f &position_offset,
                          const common::CVector3f &euler_angles);
    // It burns there, all charred, for 12 to 20 seconds; no more than two, any others left out.
    void addFire(const common::CVector3f &position);
    // Once it has all its geometry: turned to lie closest along its z, about its own middle, lit
    // by its triangles, and thrown. One without a triangle is destroyed.
    void finalizeGeometry();

    // How fast finalizeGeometry throws it.
    void setInitialVelocity(const common::CVector3f &initial_velocity);
    void setBloodType(EBloodType blood_type);
    void setBackground(EBodyPartBackground background);
    [[nodiscard]] EBloodType getBloodType() const;
    [[nodiscard]] EBodyPartBackground getBackground() const;
    [[nodiscard]] const common::CVector3f &getInitialVelocity() const;
    [[nodiscard]] const CBox &getPhysicsBox() const;
    [[nodiscard]] std::span<const common::CVector3i> getVertices() const;
    [[nodiscard]] std::span<const common::CVector3i> getNormals() const;
    [[nodiscard]] std::span<const platform::SMRGLPrimitiveQuad> getFaces() const;
    // A face's texture each.
    [[nodiscard]] std::span<const int> getFaceTextures() const;
    [[nodiscard]] std::span<const platform::SMRGLTextureBasic> getTextures() const;
    [[nodiscard]] std::span<const SBodyPartModel> getAttachedModels() const;
    [[nodiscard]] std::span<const SBodyPartFire> getFires() const;

private:
    static std::unique_ptr<CDemonActor> create(CActor &classes);

    // Destroyed, with nothing left of it, when it has no triangle; whether it was.
    bool destroyIfEmpty();
    void setupPhysicsBox();
    void fall(float delta_time);
    void harmWhatItHits(const common::CVector3f &was);
    void processFires(float delta_time);
    void spawnGore();
    void placeFire(SBodyPartFire &fire);

    void optimizeBoundingBoxRotation();
    void applyRotation(const common::CVector3f &angles);
    void centreGeometry();
    void calculateNormals();

    bool drawIfVisible(const SActorRenderOwners &owners, bool with_attached_models);
    void renderGeometry(const SActorRenderOwners &owners, int render_flags);
    void renderAttachedModels(const SActorRenderOwners &owners);

    void readGeometry(common::CTextScanner &scanner, std::size_t vertex_count,
                      std::size_t face_count, std::size_t texture_count);
    void writeGeometry(CSaveText &save) const;

    CActor &classes_;
    std::vector<common::CVector3i> vertices_;
    std::vector<common::CVector3i> normals_;
    std::vector<platform::SMRGLPrimitiveQuad> faces_;
    std::vector<int> face_textures_;
    std::vector<platform::SMRGLTextureBasic> textures_;
    std::vector<SBodyPartModel> attached_models_;
    std::vector<SBodyPartFire> fires_;
    float fire_time_remaining_ = 0.0F;
    CBoundingBox3D bounding_box_;
    CBox physics_box_;
    // Seconds until it is stopped where it is.
    float physics_timer_;
    common::CVector3f initial_velocity_;
    CDemonActor *carrier_ = nullptr;
    EBloodType blood_type_ = EBloodType::kRed;
    bool dont_use_normals_ = false;
    bool transparent_geometry_ = false;
    EBodyPartBackground background_ = EBodyPartBackground::kNotDrawn;
    bool dont_pick_me_up_ = false;
    bool is_visible_ = false;
};

} // namespace nocturne::core
