#include <gtest/gtest.h>

#include <memory>

#include "effects/backends/builtin/flangereffect.h"
#include "effects/effectchain.h"
#include "effects/effectslot.h"
#include "effects/effectsmanager.h"
#include "engine/channelhandle.h"
#include "test/mixxxtest.h"

namespace {

class EffectSlotTest : public MixxxTest {
  protected:
    void SetUp() override {
        auto pChannelHandleFactory = std::make_shared<ChannelHandleFactory>();
        m_pEffectsManager = std::make_unique<EffectsManager>(
                config(), pChannelHandleFactory);
        const QString mainGroup = QStringLiteral("[MasterOutput]");
        m_pEffectsManager->registerInputChannel(ChannelHandleAndGroup(
                pChannelHandleFactory->getOrCreateHandle(mainGroup), mainGroup));
        m_pEffectsManager->setup();
    }

    std::unique_ptr<EffectsManager> m_pEffectsManager;
};

TEST_F(EffectSlotTest, LoadEffectWithoutDefaultPreset) {
    EffectSlotPointer pSlot =
            m_pEffectsManager->getStandardEffectChain(0)->getEffectSlot(0);
    ASSERT_TRUE(pSlot);

    // The preset manager only knows the manifests from the backends, so a
    // fresh one has no default preset
    EffectManifestPointer pManifest = FlangerEffect::getManifest();
    pSlot->loadEffectWithDefaults(pManifest);
    EXPECT_FALSE(pSlot->getManifest());
}

TEST_F(EffectSlotTest, LoadEffectWithDefaultPreset) {
    EffectSlotPointer pSlot =
            m_pEffectsManager->getStandardEffectChain(0)->getEffectSlot(0);
    ASSERT_TRUE(pSlot);

    EffectManifestPointer pManifest =
            m_pEffectsManager->getBackendManager()->getManifest(
                    FlangerEffect::getId(), EffectBackendType::BuiltIn);
    ASSERT_TRUE(pManifest);
    pSlot->loadEffectWithDefaults(pManifest);
    EXPECT_EQ(pManifest, pSlot->getManifest());
}

} // namespace
