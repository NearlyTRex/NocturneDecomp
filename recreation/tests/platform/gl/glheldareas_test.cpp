#include "platform/gl/glheldareas.h"
#include "tests/mocks/platform/glrecorder.h"
#include "tests/mocks/platform/mocklog.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

namespace nocturne::platform::gl {
namespace {

using ::testing::ElementsAre;

constexpr GLuint kScene = 40;
constexpr int kSceneHeight = 480;
constexpr common::SViewport kArea{.x = 10, .y = 20, .width = 100, .height = 50};
// The first area's colour then framebuffer.
constexpr GLuint kColor = 1;
constexpr GLuint kFramebuffer = 2;

struct SHeldFixture {
    CGlRecorder gl;
    CNullLog log;
    CGlHeldAreas areas{gl.getApi(), log};
};

// Rows 20 to 69 from the top are 410 to 459 from the bottom.
TEST(CGlHeldAreas, HoldingCopiesTheAreaIntoAPlaceOfItsOwn) {
    SHeldFixture f;
    EXPECT_FALSE(f.areas.has(0));
    ASSERT_TRUE(f.areas.hold(0, kScene, kArea, kSceneHeight));
    EXPECT_TRUE(f.areas.has(0));
    EXPECT_FALSE(f.areas.has(1));
    EXPECT_THAT(f.gl.getCalls(),
                ElementsAre(glCall("GenRenderbuffers", 1, kColor),
                            glCall("BindRenderbuffer", GL_RENDERBUFFER, kColor),
                            glCall("RenderbufferStorage", GL_RENDERBUFFER, GL_RGBA8, 100, 50),
                            glCall("BindRenderbuffer", GL_RENDERBUFFER, 0),
                            glCall("GenFramebuffers", 1, kFramebuffer),
                            glCall("BindFramebuffer", GL_FRAMEBUFFER, kFramebuffer),
                            glCall("FramebufferRenderbuffer", GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0,
                                   GL_RENDERBUFFER, kColor),
                            glCall("CheckFramebufferStatus", GL_FRAMEBUFFER),
                            glCall("BindFramebuffer", GL_READ_FRAMEBUFFER, kScene),
                            glCall("BlitFramebuffer", 10, 410, 110, 460, 0, 0, 100, 50,
                                   GL_COLOR_BUFFER_BIT, GL_NEAREST),
                            glCall("BindFramebuffer", GL_FRAMEBUFFER, kScene)));
}

TEST(CGlHeldAreas, AnAreaGoesBackWhereItWasAsOftenAsAsked) {
    SHeldFixture f;
    ASSERT_TRUE(f.areas.hold(3, kScene, kArea, kSceneHeight));
    for (int i = 0; i < 2; ++i) {
        f.gl.clear();
        f.areas.giveBack(3, kScene, kSceneHeight);
        EXPECT_THAT(f.gl.getCalls(),
                    ElementsAre(glCall("BindFramebuffer", GL_READ_FRAMEBUFFER, kFramebuffer),
                                glCall("BindFramebuffer", GL_DRAW_FRAMEBUFFER, kScene),
                                glCall("BlitFramebuffer", 0, 0, 100, 50, 10, 410, 110, 460,
                                       GL_COLOR_BUFFER_BIT, GL_NEAREST),
                                glCall("BindFramebuffer", GL_FRAMEBUFFER, kScene)));
    }
}

TEST(CGlHeldAreas, HoldingAgainReplacesWhatThePlaceHad) {
    SHeldFixture f;
    ASSERT_TRUE(f.areas.hold(0, kScene, kArea, kSceneHeight));
    f.gl.clear();
    ASSERT_TRUE(f.areas.hold(0, kScene, kArea, kSceneHeight));
    EXPECT_THAT(f.gl.getCalls("DeleteFramebuffers"),
                ElementsAre(glCall("DeleteFramebuffers", 1, kFramebuffer)));
    EXPECT_THAT(f.gl.getCalls("DeleteRenderbuffers"),
                ElementsAre(glCall("DeleteRenderbuffers", 1, kColor)));
}

TEST(CGlHeldAreas, DroppingOnePlaceLeavesTheOthers) {
    SHeldFixture f;
    ASSERT_TRUE(f.areas.hold(0, kScene, kArea, kSceneHeight));
    ASSERT_TRUE(f.areas.hold(1, kScene, kArea, kSceneHeight));
    f.areas.drop(0);
    f.areas.drop(0);
    EXPECT_EQ(f.gl.count("DeleteFramebuffers"), 1U);
    EXPECT_FALSE(f.areas.has(0));
    EXPECT_TRUE(f.areas.has(1));
    f.areas.dropAll();
    EXPECT_FALSE(f.areas.has(1));
    EXPECT_EQ(f.gl.count("DeleteFramebuffers"), 2U);
}

TEST(CGlHeldAreas, WhatIsStillHeldGoesWithThem) {
    const CGlRecorder gl;
    CNullLog log;
    {
        CGlHeldAreas areas(gl.getApi(), log);
        ASSERT_TRUE(areas.hold(0, kScene, kArea, kSceneHeight));
    }
    EXPECT_EQ(gl.count("DeleteFramebuffers"), 1U);
    EXPECT_EQ(gl.count("DeleteRenderbuffers"), 1U);
}

TEST(CGlHeldAreas, AnAreaGlCannotCompleteIsNotHeld) {
    SHeldFixture f;
    f.gl.framebuffer_status = GL_FRAMEBUFFER_UNSUPPORTED;
    EXPECT_FALSE(f.areas.hold(0, kScene, kArea, kSceneHeight));
    EXPECT_FALSE(f.areas.has(0));
    EXPECT_EQ(f.gl.count("BlitFramebuffer"), 0U);
    EXPECT_EQ(f.gl.count("DeleteFramebuffers"), 1U);
    EXPECT_THAT(f.gl.getCalls("BindFramebuffer").back(),
                glCall("BindFramebuffer", GL_FRAMEBUFFER, kScene));
}

} // namespace
} // namespace nocturne::platform::gl
