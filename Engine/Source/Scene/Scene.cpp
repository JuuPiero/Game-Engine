#include "Scene/Scene.h"
#include "Scene/Entity.h"
#include "Scene/Components.h"
#include "Scene/ScriptableEntity.h"
#include "Core/Log.h"

#include <box2d/b2_world.h>
#include <box2d/b2_body.h>
#include <box2d/b2_fixture.h>
#include <box2d/b2_polygon_shape.h>
#include <box2d/b2_circle_shape.h>
#include <glm/glm.hpp>

namespace Engine {

    Scene::~Scene() {
        if (m_PhysicsWorld) OnPhysicsStop();
    }

    Entity Scene::CreateEntity(const std::string& name) {
        Entity entity{ m_Registry.create(), this };
        entity.AddComponent<TransformComponent>();
        auto& tag = entity.AddComponent<TagComponent>();
        tag.Tag = name.empty() ? "Entity" : name;
        return entity;
    }

    void Scene::DestroyEntity(Entity entity) {
        m_Registry.destroy(entity.GetHandle());
    }

    void Scene::OnViewportResize(uint32_t width, uint32_t height) {
        auto view = m_Registry.view<CameraComponent>();
        for (auto e : view) {
            auto& cameraComponent = view.get<CameraComponent>(e);
            if (!cameraComponent.FixedAspectRatio) {
                cameraComponent.Camera.SetViewportSize(width, height);
            }
        }
    }

    Entity Scene::GetPrimaryCameraEntity() {
        auto view = m_Registry.view<CameraComponent>();
        for (auto e : view) {
            if (view.get<CameraComponent>(e).Primary) {
                return Entity{ e, this };
            }
        }
        return {};
    }

    static b2BodyType ToBox2DBodyType(Rigidbody2DComponent::BodyType type) {
        switch (type) {
            case Rigidbody2DComponent::BodyType::Static:    return b2_staticBody;
            case Rigidbody2DComponent::BodyType::Dynamic:   return b2_dynamicBody;
            case Rigidbody2DComponent::BodyType::Kinematic: return b2_kinematicBody;
        }
        return b2_staticBody;
    }

    void Scene::OnPhysicsStart() {
        b2World* world = new b2World(b2Vec2(0.0f, -9.8f));
        m_PhysicsWorld = world;

        auto view = m_Registry.view<Rigidbody2DComponent>();
        for (auto e : view) {
            Entity entity{ e, this };
            auto& transform = entity.GetComponent<TransformComponent>();
            auto& rb = entity.GetComponent<Rigidbody2DComponent>();

            b2BodyDef bodyDef;
            bodyDef.type = ToBox2DBodyType(rb.Type);
            bodyDef.position.Set(transform.Translation.x, transform.Translation.y);
            bodyDef.angle = glm::radians(transform.Rotation.z);
            bodyDef.fixedRotation = rb.FixedRotation;

            b2Body* body = world->CreateBody(&bodyDef);
            rb.RuntimeBody = body;

            if (entity.HasComponent<BoxCollider2DComponent>()) {
                auto& bc = entity.GetComponent<BoxCollider2DComponent>();

                b2PolygonShape shape;
                shape.SetAsBox(bc.Size.x * transform.Scale.x, bc.Size.y * transform.Scale.y,
                                b2Vec2(bc.Offset.x, bc.Offset.y), 0.0f);

                b2FixtureDef fixtureDef;
                fixtureDef.shape = &shape;
                fixtureDef.density = bc.Density;
                fixtureDef.friction = bc.Friction;
                fixtureDef.restitution = bc.Restitution;
                fixtureDef.restitutionThreshold = bc.RestitutionThreshold;
                bc.RuntimeFixture = body->CreateFixture(&fixtureDef);
            }

            if (entity.HasComponent<CircleCollider2DComponent>()) {
                auto& cc = entity.GetComponent<CircleCollider2DComponent>();

                b2CircleShape shape;
                shape.m_p.Set(cc.Offset.x, cc.Offset.y);
                shape.m_radius = transform.Scale.x * cc.Radius;

                b2FixtureDef fixtureDef;
                fixtureDef.shape = &shape;
                fixtureDef.density = cc.Density;
                fixtureDef.friction = cc.Friction;
                fixtureDef.restitution = cc.Restitution;
                fixtureDef.restitutionThreshold = cc.RestitutionThreshold;
                cc.RuntimeFixture = body->CreateFixture(&fixtureDef);
            }
        }

        Log::Info("Physics simulation started");
    }

    void Scene::OnPhysicsStop() {
        auto view = m_Registry.view<Rigidbody2DComponent>();
        for (auto e : view) {
            view.get<Rigidbody2DComponent>(e).RuntimeBody = nullptr;
        }

        delete static_cast<b2World*>(m_PhysicsWorld);
        m_PhysicsWorld = nullptr;

        Log::Info("Physics simulation stopped");
    }

    void Scene::OnRuntimeStart() {
        OnPhysicsStart();

        // Awake pass first for every script...
        m_Registry.view<NativeScriptComponent>().each([this](auto entityHandle, auto& nsc) {
            if (!nsc.Instance) {
                nsc.Instance = nsc.InstantiateScript();
                nsc.Instance->m_Entity = Entity{ entityHandle, this };
                nsc.Instance->OnAwake();
            }
        });
        // ...then Start, once every script has Awoken (matches Unity's ordering).
        m_Registry.view<NativeScriptComponent>().each([](auto, auto& nsc) {
            if (nsc.Instance) nsc.Instance->OnStart();
        });
    }

    void Scene::OnRuntimeStop() {
        m_Registry.view<NativeScriptComponent>().each([](auto, auto& nsc) {
            if (nsc.Instance) {
                nsc.Instance->OnDestroy();
                nsc.DestroyScript(&nsc);
            }
        });

        OnPhysicsStop();
    }

    void Scene::OnUpdateRuntime(float deltaTime) {
        m_Registry.view<NativeScriptComponent>().each([deltaTime](auto, auto& nsc) {
            if (nsc.Instance) nsc.Instance->OnUpdate(deltaTime);
        });

        // Physics step
        if (m_PhysicsWorld) {
            b2World* world = static_cast<b2World*>(m_PhysicsWorld);
            world->Step(deltaTime, 6, 2);

            auto view = m_Registry.view<Rigidbody2DComponent>();
            for (auto e : view) {
                Entity entity{ e, this };
                auto& rb = entity.GetComponent<Rigidbody2DComponent>();
                auto& transform = entity.GetComponent<TransformComponent>();

                b2Body* body = static_cast<b2Body*>(rb.RuntimeBody);
                const b2Vec2& position = body->GetPosition();
                transform.Translation.x = position.x;
                transform.Translation.y = position.y;
                transform.Rotation.z = glm::degrees(body->GetAngle());
            }
        }
    }

}
