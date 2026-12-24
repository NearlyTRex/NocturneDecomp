#pragma once

#include "common/fwd.h"
#include "common/math/vector2i.h"
#include "common/math/vector3f.h"
#include "core/color3f.h"
#include "core/fwd.h"
#include "core/rect.h"

#include <array>
#include <cstdint>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nocturne::core {

// One of a set's lights, as the .SET file describes it.
class C3DSLight {
public:
    // The cameras a light can say it is seen from.
    static constexpr int kMaxCameras = 250;
    static constexpr int kMaxFilters = 32;
    // The light type of a spotlight, the lights master lights are made for.
    static constexpr int kSpotlightType = 0;
    // The light type of an omni light, which lights the colour of what it reaches.
    static constexpr int kOmniType = 1;

    C3DSLight();

    // From a .SET file of the version. Fields older files lack get defaults; the rest keep what
    // the light had where the file has no number.
    void load(common::CTextScanner &scanner, int set_file_version);
    // The light's master light: a light of its size, placed, turned and named as it is, with the
    // filters it names loaded into the cache.
    [[nodiscard]] std::unique_ptr<CDemonLight> create(const SDemonLightOwners &owners,
                                                      CFilterCache &filter_cache);
    // Moves, turns and names the light as this one, and gives it this one's aspect, intensity and
    // moving filter.
    void apply(CDemonLight &light);
    void doNothing();
    // A frame of the light, delta_time in seconds and delta_time_int in 65536ths: its filters
    // step on as each one's time runs out and drift, the beam taking the frame's filter when
    // asked, and a light on less than all the time flickers in its cycle. Lights off turn it off,
    // and lights on again give a steady one back as it was.
    void process(CDemonLight &light, bool apply_filter, float delta_time, int delta_time_int,
                 bool lights_on);
    void advanceFilter(CDemonLight *light);
    void setFilterFrame(int frame_index, CDemonLight *light);
    // A filter after the rest, shown for the duration, taken from the cache as the light blends
    // them. A 33rd is fatal.
    void addFilter(std::string_view filter_name, float duration, int filter_mode,
                   CFilterCache &filter_cache);
    int isVisible();

    [[nodiscard]] int getLightType() const;
    [[nodiscard]] const std::string &getName() const;
    [[nodiscard]] const common::CVector3f &getPos() const;
    // Angles in radians about x, y and z.
    [[nodiscard]] const common::CVector3f &getOrient() const;
    [[nodiscard]] float getFov() const;
    [[nodiscard]] float getAspect() const;
    [[nodiscard]] float getIntensity() const;
    // For each camera, whether the light shows in its view, and where.
    [[nodiscard]] std::span<const std::uint8_t> getVisibleFlags() const;
    [[nodiscard]] std::span<const CRect> getCameraLightBounds() const;
    [[nodiscard]] const CColor3f &getColor() const;
    [[nodiscard]] float getAttenStart() const;
    [[nodiscard]] float getAttenEnd() const;
    [[nodiscard]] float getAttenEndSquared() const;
    [[nodiscard]] float getAttenEndReciprocal() const;
    [[nodiscard]] float getOnTime() const;
    [[nodiscard]] float getCycleTime() const;
    // As the file gave it, which may be negative; the filters below number none then.
    [[nodiscard]] int getFilterCount() const;
    [[nodiscard]] int getBlendFilter() const;
    [[nodiscard]] std::span<const std::string> getFilterNames() const;
    [[nodiscard]] std::span<const float> getFilterDurations() const;
    [[nodiscard]] std::span<const int> getFilterIndices() const;
    [[nodiscard]] int getMoveFilter() const;
    [[nodiscard]] const common::CVector2i &getFilterVel() const;
    [[nodiscard]] const common::CVector2i &getFilterPos() const;
    [[nodiscard]] const common::CVector2i &getSize() const;
    [[nodiscard]] int getCurrentFilterFrame() const;
    // The cache's filter for each name; null until create.
    [[nodiscard]] std::span<CDemonFilter *const> getFilters() const;

private:
    void placeLight(CDemonLight &light) const;
    void loadFilters(common::CTextScanner &scanner, int set_file_version);
    void loadVisibility(common::CTextScanner &scanner, int set_file_version);

    int light_type_ = 0;
    std::string name_;
    common::CVector3f pos_;
    common::CVector3f orient_;
    float fov_ = 28.0F;
    float aspect_ = 1.0F;
    float intensity_ = 1.0F;
    std::array<std::uint8_t, kMaxCameras> visible_flags_{};
    std::array<CRect, kMaxCameras> camera_light_bounds_{};
    CColor3f color_;
    float atten_start_ = 0.0F;
    float atten_end_ = 0.0F;
    float atten_end_squared_ = 0.0F;
    float atten_end_reciprocal_ = 0.0F;
    float on_time_ = 1.0F;
    float cycle_time_ = 1.0F;
    int filter_count_ = 0;
    int blend_filter_ = 0;
    std::vector<std::string> filter_names_;
    std::vector<float> filter_durations_;
    std::vector<int> filter_indices_;
    std::vector<CDemonFilter *> filters_;
    int move_filter_ = 0;
    common::CVector2i filter_vel_;
    common::CVector2i filter_pos_;
    common::CVector2i size_{.x = 256, .y = 256};
    int current_filter_frame_ = 0;
    // How long the filter frame and the on and off cycle have run, in seconds.
    float filter_frame_elapsed_ = 0.0F;
    float cycle_elapsed_ = 0.0F;
    // Whether the light was lit as the lights went off, until they come on again.
    std::optional<bool> lit_before_lights_off_;
};

} // namespace nocturne::core
