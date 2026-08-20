#pragma once
#include "Scene/ScriptableEntity.h"
#include "Scene/Components.h"
#include "Scripting/ScriptRegistration.h"
#include <cmath>

// Hot-reloadable demo script: pulses the entity's scale over time.
// Try it: change PULSE_SPEED or PULSE_AMOUNT below, click "Reload Scripts" in the
// editor toolbar, then press Play again — no editor restart or engine rebuild needed,
// just this module gets recompiled and reloaded.
class PulseScript : public Engine::ScriptableEntity {
protected:
    void OnStart() override {
        m_BaseScale = GetComponent<Engine::TransformComponent>().Scale;
        m_Time = 0.0f;
    }

    void OnUpdate(float deltaTime) override {
        constexpr float PULSE_SPEED = 6.0f;
        constexpr float PULSE_AMOUNT = 0.4f;

        m_Time += deltaTime;
        float factor = 1.0f + PULSE_AMOUNT * sinf(m_Time * PULSE_SPEED);
        GetComponent<Engine::TransformComponent>().Scale = m_BaseScale * factor;
    }

private:
    glm::vec3 m_BaseScale{ 1.0f };
    float m_Time = 0.0f;
};

REGISTER_SCRIPT(PulseScript)
