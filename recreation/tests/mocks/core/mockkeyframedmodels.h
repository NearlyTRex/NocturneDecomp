#pragma once

#include "core/dmodel/keyframedmodel.h"
#include "core/dmodel/keyframedmodels.h"
#include "engine/dosio/dosio.h"
#include "tests/mocks/platform/mockfilesystem.h"

#include <gmock/gmock.h>

#include <string_view>

namespace nocturne::core {

// Every model asked for is one model with no frames, unless the test says otherwise: a hero's
// inventory finds its ammunition counter's model as the hero is made.
class MockKeyFramedModels : public IKeyFramedModels {
public:
    MockKeyFramedModels() {
        ON_CALL(*this, loadModel(::testing::_)).WillByDefault(::testing::ReturnRef(empty_model_));
    }

    MOCK_METHOD(CKeyFramedModel &, loadModel, (std::string_view filename), (override));
    MOCK_METHOD(void, loadOwnedModel, (CKeyFramedModel & model, std::string_view filename),
                (override));

private:
    ::testing::NiceMock<platform::MockFileSystem> file_system_;
    engine::CDosIo dosio_{file_system_};
    CKeyFramedModel empty_model_{dosio_};
};

} // namespace nocturne::core
