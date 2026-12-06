// EditorEntityManager.h
#pragma once
#include "imgui.h"
#include "scene/Scene.hpp"
#include <entt.hpp>
#include <scene/Components.hpp>
#include <string>

class EditorEntityManager
{
  public:
    explicit EditorEntityManager(Scene &scene) : m_registry(scene.Registry()) {}

    // --- Создание ---
    entt::entity CreateEntity(const std::string &name = "New Entity")
    {
        auto e = m_registry.create();
        m_registry.emplace<NameComponent>(e, name);
        m_registry.emplace<Transform>(e);
        m_registry.emplace<ChildrenComponent>(e);
        Select(e);
        return e;
    }

    // --- Удаление (с каскадом по детям) ---
    void DestroyEntity(entt::entity e)
    {
        if (!m_registry.valid(e))
            return;
        DestroyRecursive(e);
        if (m_selected == e)
            m_selected = entt::null;
    }

    // --- Выбор ---
    void Select(entt::entity e) { m_selected = e; }
    entt::entity GetSelected() const { return m_selected; }
    bool HasSelection() const { return m_registry.valid(m_selected); }

    // --- Иерархия ---
    void SetParent(entt::entity child, entt::entity parent)
    {
        if (!m_registry.valid(child) || !m_registry.valid(parent))
            return;
        if (child == parent)
            return;

        // Отцепить от старого родителя
        if (auto *pc = m_registry.try_get<ParentComponent>(child))
        {
            if (auto *oldChildren = m_registry.try_get<ChildrenComponent>(pc->parent))
            {
                auto &v = oldChildren->children;
                v.erase(std::remove(v.begin(), v.end(), child), v.end());
            }
        }

        m_registry.emplace_or_replace<ParentComponent>(child, parent);
        m_registry.get_or_emplace<ChildrenComponent>(parent).children.push_back(child);
    }

    // --- Отрисовка панели (ImGui) ---
    void DrawHierarchyPanel()
    {
        ImGui::Begin("Hierarchy");

        if (ImGui::Button("Add Entity"))
        {
            CreateEntity();
        }
        ImGui::Separator();

        // Рисуем только корневые сущности (без родителя)
        for (auto e : m_registry.view<NameComponent>())
        {
            if (m_registry.all_of<ParentComponent>(e))
                continue;
            DrawEntityNode(e);
        }

        // Клик по пустому месту — снять выделение
        if (ImGui::IsWindowHovered() && ImGui::IsMouseClicked(0) && !ImGui::IsAnyItemHovered())
        {
            Select(entt::null);
        }

        ImGui::End();
    }

    void DrawInspectorPanel()
    {
        ImGui::Begin("Inspector");
        if (!HasSelection())
        {
            ImGui::TextDisabled("No entity selected");
            ImGui::End();
            return;
        }

        auto e = m_selected;

        // Имя
        if (auto *name = m_registry.try_get<NameComponent>(e))
        {
            char buf[128];
            strncpy(buf, name->name.c_str(), sizeof(buf) - 1);
            buf[sizeof(buf) - 1] = 0;
            if (ImGui::InputText("Name", buf, sizeof(buf)))
            {
                name->name = buf;
            }
        }

        // Transform
        if (auto *t = m_registry.try_get<Transform>(e))
        {
            ImGui::DragFloat3("Position", &t->x, 0.1f);
        }

        if (auto *s = m_registry.try_get<SpriteComponent>(e))
        {
            ImGui::ColorEdit4("Color", s->color);
        }

        // 1. Отрисовка SpriteComponent, ЕСЛИ он есть у сущности
        if (auto *sprite = m_registry.try_get<SpriteComponent>(e))
        {
            // CollapsingHeader позволяет сворачивать компонент как в Unity
            if (ImGui::CollapsingHeader("Sprite", ImGuiTreeNodeFlags_DefaultOpen))
            {
                ImGui::DragFloat2("Size", &sprite->width, 1.0f, 1.0f, 2000.0f);
                ImGui::ColorEdit4("Color", sprite->color);

                // Кнопка удаления только этого компонента (не всей сущности)
                if (ImGui::Button("Remove Sprite"))
                {
                    m_registry.remove<SpriteComponent>(e);
                }
            }
        }

        ImGui::Separator();

        // 2. Кнопка "+ Add Component" со всплывающим меню
        if (ImGui::Button("+ Add Component", ImVec2(-1, 0)))
        { // -1 растянет кнопку на всю ширину панели
            ImGui::OpenPopup("AddComponentPopup");
        }

        if (ImGui::BeginPopup("AddComponentPopup"))
        {
            // Показываем пункт только если этого компонента еще нет на сущности
            if (!m_registry.all_of<SpriteComponent>(e))
            {
                if (ImGui::MenuItem("Sprite Component"))
                {
                    m_registry.emplace<SpriteComponent>(e);
                    ImGui::CloseCurrentPopup();
                }
            }

            // Сюда в будущем легко дописывать новые компоненты по аналогии:
            // if (!m_registry.all_of<RigidbodyComponent>(e)) { ... }

            ImGui::EndPopup();
        }

        // Кнопка удаления
        ImGui::Separator();
        if (ImGui::Button("Delete Entity"))
        {
            DestroyEntity(e);
        }

        ImGui::End();
    }

  private:
    void DestroyRecursive(entt::entity e)
    {
        if (!m_registry.valid(e))
            return;
        if (auto *children = m_registry.try_get<ChildrenComponent>(e))
        {
            auto copy = children->children; // копия, т.к. вектор изменится
            for (auto child : copy)
                DestroyRecursive(child);
        }
        m_registry.destroy(e);
    }

    void DrawEntityNode(entt::entity e)
    {
        auto *name = m_registry.try_get<NameComponent>(e);
        if (!name)
            return;

        ImGuiTreeNodeFlags flags =
            ImGuiTreeNodeFlags_OpenOnArrow | ImGuiTreeNodeFlags_SpanAvailWidth;
        if (e == m_selected)
            flags |= ImGuiTreeNodeFlags_Selected;

        bool hasChildren = false;
        if (auto *ch = m_registry.try_get<ChildrenComponent>(e))
        {
            hasChildren = !ch->children.empty();
        }
        if (!hasChildren)
            flags |= ImGuiTreeNodeFlags_Leaf;

        bool open = ImGui::TreeNodeEx((void *)(uintptr_t)e, flags, "%s", name->name.c_str());

        if (ImGui::IsItemClicked())
            Select(e);

        // Контекстное меню
        if (ImGui::BeginPopupContextItem())
        {
            Select(e);
            if (ImGui::MenuItem("Delete"))
                DestroyEntity(e);
            ImGui::EndPopup();
        }

        if (open)
        {
            if (auto *ch = m_registry.try_get<ChildrenComponent>(e))
            {
                auto copy = ch->children;
                for (auto child : copy)
                {
                    if (m_registry.valid(child))
                        DrawEntityNode(child);
                }
            }
            ImGui::TreePop();
        }
    }

    entt::registry &m_registry;
    entt::entity m_selected = entt::null;
};
