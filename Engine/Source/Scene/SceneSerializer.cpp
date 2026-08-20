#include "Scene/SceneSerializer.h"
#include "Scene/Entity.h"
#include "Scene/Components.h"
#include "Core/Log.h"
#include <nlohmann/json.hpp>
#include <fstream>

using json = nlohmann::json;

namespace Engine {

    static json Vec2ToJson(const glm::vec2& v) { return json::array({ v.x, v.y }); }
    static json Vec3ToJson(const glm::vec3& v) { return json::array({ v.x, v.y, v.z }); }
    static json Vec4ToJson(const glm::vec4& v) { return json::array({ v.x, v.y, v.z, v.w }); }

    static glm::vec2 JsonToVec2(const json& j) { return { j[0].get<float>(), j[1].get<float>() }; }
    static glm::vec3 JsonToVec3(const json& j) { return { j[0].get<float>(), j[1].get<float>(), j[2].get<float>() }; }
    static glm::vec4 JsonToVec4(const json& j) { return { j[0].get<float>(), j[1].get<float>(), j[2].get<float>(), j[3].get<float>() }; }

    static const char* BodyTypeToString(Rigidbody2DComponent::BodyType type) {
        switch (type) {
            case Rigidbody2DComponent::BodyType::Static:    return "Static";
            case Rigidbody2DComponent::BodyType::Dynamic:   return "Dynamic";
            case Rigidbody2DComponent::BodyType::Kinematic: return "Kinematic";
        }
        return "Static";
    }

    static Rigidbody2DComponent::BodyType BodyTypeFromString(const std::string& s) {
        if (s == "Dynamic") return Rigidbody2DComponent::BodyType::Dynamic;
        if (s == "Kinematic") return Rigidbody2DComponent::BodyType::Kinematic;
        return Rigidbody2DComponent::BodyType::Static;
    }

    bool SceneSerializer::Serialize(const std::string& filepath) {
        json root;
        root["Scene"] = m_Scene->GetName();
        json entities = json::array();

        auto view = m_Scene->GetAllEntitiesWith<TagComponent>();
        for (auto handle : view) {
            Entity entity{ handle, m_Scene };
            json entityJson;
            entityJson["Entity"] = entity.GetID();
            entityJson["TagComponent"] = { { "Tag", entity.GetComponent<TagComponent>().Tag } };

            auto& t = entity.GetComponent<TransformComponent>();
            entityJson["TransformComponent"] = {
                { "Translation", Vec3ToJson(t.Translation) },
                { "Rotation", Vec3ToJson(t.Rotation) },
                { "Scale", Vec3ToJson(t.Scale) }
            };

            if (entity.HasComponent<SpriteRendererComponent>()) {
                auto& sr = entity.GetComponent<SpriteRendererComponent>();
                entityJson["SpriteRendererComponent"] = { { "Color", Vec4ToJson(sr.Color) }, { "Texture", sr.Texture } };
            }
            if (entity.HasComponent<CircleRendererComponent>()) {
                auto& c = entity.GetComponent<CircleRendererComponent>();
                entityJson["CircleRendererComponent"] = { { "Color", Vec4ToJson(c.Color) }, { "Thickness", c.Thickness }, { "Fade", c.Fade } };
            }
            if (entity.HasComponent<ScriptComponent>()) {
                entityJson["ScriptComponent"] = { { "ClassName", entity.GetComponent<ScriptComponent>().ClassName } };
            }
            if (entity.HasComponent<CameraComponent>()) {
                auto& cc = entity.GetComponent<CameraComponent>();
                entityJson["CameraComponent"] = {
                    { "Primary", cc.Primary },
                    { "FixedAspectRatio", cc.FixedAspectRatio },
                    { "OrthographicSize", cc.Camera.GetOrthographicSize() },
                    { "OrthographicNear", cc.Camera.GetOrthographicNearClip() },
                    { "OrthographicFar", cc.Camera.GetOrthographicFarClip() }
                };
            }
            if (entity.HasComponent<Rigidbody2DComponent>()) {
                auto& rb = entity.GetComponent<Rigidbody2DComponent>();
                entityJson["Rigidbody2DComponent"] = { { "Type", BodyTypeToString(rb.Type) }, { "FixedRotation", rb.FixedRotation } };
            }
            if (entity.HasComponent<BoxCollider2DComponent>()) {
                auto& bc = entity.GetComponent<BoxCollider2DComponent>();
                entityJson["BoxCollider2DComponent"] = {
                    { "Offset", Vec2ToJson(bc.Offset) }, { "Size", Vec2ToJson(bc.Size) },
                    { "Density", bc.Density }, { "Friction", bc.Friction },
                    { "Restitution", bc.Restitution }, { "RestitutionThreshold", bc.RestitutionThreshold }
                };
            }
            if (entity.HasComponent<CircleCollider2DComponent>()) {
                auto& cc = entity.GetComponent<CircleCollider2DComponent>();
                entityJson["CircleCollider2DComponent"] = {
                    { "Offset", Vec2ToJson(cc.Offset) }, { "Radius", cc.Radius },
                    { "Density", cc.Density }, { "Friction", cc.Friction },
                    { "Restitution", cc.Restitution }, { "RestitutionThreshold", cc.RestitutionThreshold }
                };
            }

            entities.push_back(entityJson);
        }
        root["Entities"] = entities;

        std::ofstream file(filepath);
        if (!file.is_open()) {
            Log::Error("Could not open file for writing: " + filepath);
            return false;
        }
        file << root.dump(2);
        Log::Info("Scene saved to " + filepath);
        return true;
    }

    bool SceneSerializer::Deserialize(const std::string& filepath) {
        std::ifstream file(filepath);
        if (!file.is_open()) {
            Log::Error("Could not open file for reading: " + filepath);
            return false;
        }

        json root;
        try {
            file >> root;
        } catch (const std::exception& ex) {
            Log::Error(std::string("Failed to parse scene file: ") + ex.what());
            return false;
        }

        m_Scene->SetName(root.value("Scene", std::string("Untitled Scene")));

        for (auto& entityJson : root.value("Entities", json::array())) {
            std::string name = entityJson.contains("TagComponent") ? entityJson["TagComponent"].value("Tag", std::string("Entity")) : "Entity";
            Entity entity = m_Scene->CreateEntity(name);

            if (entityJson.contains("TransformComponent")) {
                auto& t = entity.GetComponent<TransformComponent>();
                auto& tj = entityJson["TransformComponent"];
                t.Translation = JsonToVec3(tj["Translation"]);
                t.Rotation = JsonToVec3(tj["Rotation"]);
                t.Scale = JsonToVec3(tj["Scale"]);
            }
            if (entityJson.contains("SpriteRendererComponent")) {
                auto& sj = entityJson["SpriteRendererComponent"];
                auto& sr = entity.AddComponent<SpriteRendererComponent>(JsonToVec4(sj["Color"]));
                sr.Texture = sj.value("Texture", std::string());
            }
            if (entityJson.contains("CircleRendererComponent")) {
                auto& cj = entityJson["CircleRendererComponent"];
                auto& c = entity.AddComponent<CircleRendererComponent>(JsonToVec4(cj["Color"]));
                c.Thickness = cj.value("Thickness", 1.0f);
                c.Fade = cj.value("Fade", 0.005f);
            }
            if (entityJson.contains("ScriptComponent")) {
                entity.AddComponent<ScriptComponent>(entityJson["ScriptComponent"].value("ClassName", std::string()));
            }
            if (entityJson.contains("CameraComponent")) {
                auto& cj = entityJson["CameraComponent"];
                auto& cc = entity.AddComponent<CameraComponent>();
                cc.Primary = cj.value("Primary", true);
                cc.FixedAspectRatio = cj.value("FixedAspectRatio", false);
                cc.Camera.SetOrthographicSize(cj.value("OrthographicSize", 10.0f));
                cc.Camera.SetOrthographicNearClip(cj.value("OrthographicNear", -1.0f));
                cc.Camera.SetOrthographicFarClip(cj.value("OrthographicFar", 1.0f));
            }
            if (entityJson.contains("Rigidbody2DComponent")) {
                auto& rj = entityJson["Rigidbody2DComponent"];
                auto& rb = entity.AddComponent<Rigidbody2DComponent>();
                rb.Type = BodyTypeFromString(rj.value("Type", std::string("Static")));
                rb.FixedRotation = rj.value("FixedRotation", false);
            }
            if (entityJson.contains("BoxCollider2DComponent")) {
                auto& bj = entityJson["BoxCollider2DComponent"];
                auto& bc = entity.AddComponent<BoxCollider2DComponent>();
                bc.Offset = JsonToVec2(bj["Offset"]);
                bc.Size = JsonToVec2(bj["Size"]);
                bc.Density = bj.value("Density", 1.0f);
                bc.Friction = bj.value("Friction", 0.5f);
                bc.Restitution = bj.value("Restitution", 0.0f);
                bc.RestitutionThreshold = bj.value("RestitutionThreshold", 0.5f);
            }
            if (entityJson.contains("CircleCollider2DComponent")) {
                auto& cj = entityJson["CircleCollider2DComponent"];
                auto& cc = entity.AddComponent<CircleCollider2DComponent>();
                cc.Offset = JsonToVec2(cj["Offset"]);
                cc.Radius = cj.value("Radius", 0.5f);
                cc.Density = cj.value("Density", 1.0f);
                cc.Friction = cj.value("Friction", 0.5f);
                cc.Restitution = cj.value("Restitution", 0.0f);
                cc.RestitutionThreshold = cj.value("RestitutionThreshold", 0.5f);
            }
        }

        Log::Info("Scene loaded from " + filepath);
        return true;
    }

}
