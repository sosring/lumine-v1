#include "Scene.hpp"

#include <glm/ext/matrix_transform.hpp>
#include <memory>
#include <utility>

std::shared_ptr<Model> Scene::GetModel(int index)
{
    if (!m_modelCache[index])
        m_modelCache[index] = std::make_shared<Model>(models[index].path);

    return m_modelCache[index];
}

void Scene::LoadScene()
{
    m_pointLight.gizmo = std::make_unique<Model>(models[3].path); // Moon
    RebuildGrid();
}

void Scene::SetModel(int index)
{
    auto model = GetModel(index);
    m_selectedModel = index;

    for (auto &obj : objects)
        obj.model = model;
}

void Scene::SetGrid(int rows, int columns)
{
    m_rows = rows;
    m_columns = columns;
    RebuildGrid();
}

void Scene::RebuildGrid()
{
    auto model = GetModel(m_selectedModel);

    objects.clear();
    objects.reserve(m_rows * m_columns);

    for (int row = 0; row < m_rows; row++)
    {
        for (int col = 0; col < m_columns; col++)
        {
            SceneObject obj{model};
            obj.position = glm::vec3(col * 5.0f, 0.0f, row * -5.0f);
            objects.push_back(std::move(obj));
        }
    }
}
