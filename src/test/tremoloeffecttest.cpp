#include <gtest/gtest.h>

#include <QMap>
#include <cmath>

#include "effects/backends/builtin/tremoloeffect.h"
#include "engine/effects/groupfeaturestate.h"
#include "util/samplebuffer.h"

namespace {

class TremoloEffectTest : public testing::Test {
  protected:
    TremoloEffectTest()
            : m_engineParameters(mixxx::audio::SampleRate(44100), 1024),
              m_input(m_engineParameters.samplesPerBuffer()),
              m_output(m_engineParameters.samplesPerBuffer()) {
        const EffectManifestPointer pManifest = TremoloEffect::getManifest();
        QMap<QString, EngineEffectParameterPointer> parameters;
        for (const auto& pManifestParameter : pManifest->parameters()) {
            parameters.insert(pManifestParameter->id(),
                    EngineEffectParameterPointer(
                            new EngineEffectParameter(pManifestParameter)));
        }
        m_effect.loadEngineEffectParameters(parameters);
        m_input.fill(0.5f);
    }

    void process(const GroupFeatureState& groupFeatures) {
        TremoloState state(m_engineParameters);
        m_effect.processChannel(&state,
                m_input.data(),
                m_output.data(),
                m_engineParameters,
                EffectEnableState::Enabling,
                groupFeatures);
        m_effect.processChannel(&state,
                m_input.data(),
                m_output.data(),
                m_engineParameters,
                EffectEnableState::Enabled,
                groupFeatures);
    }

    bool outputIsFinite() const {
        for (SINT i = 0; i < m_output.size(); ++i) {
            if (!std::isfinite(m_output[i])) {
                return false;
            }
        }
        return true;
    }

    mixxx::EngineParameters m_engineParameters;
    mixxx::SampleBuffer m_input;
    mixxx::SampleBuffer m_output;
    TremoloEffect m_effect;
};

TEST_F(TremoloEffectTest, ZeroBeatLength) {
    // BpmControl reports a zero beat length when the previous and next
    // beat are at the same position
    GroupFeatureState groupFeatures;
    groupFeatures.beat_length = GroupFeatureBeatLength{0.0, 1.0};
    groupFeatures.beat_fraction_buffer_end = 0.0;

    process(groupFeatures);
    EXPECT_TRUE(outputIsFinite());
}

TEST_F(TremoloEffectTest, NormalBeatLength) {
    GroupFeatureState groupFeatures;
    groupFeatures.beat_length = GroupFeatureBeatLength{0.5, 1.0};
    groupFeatures.beat_fraction_buffer_end = 0.25;

    process(groupFeatures);
    EXPECT_TRUE(outputIsFinite());
}

} // namespace
