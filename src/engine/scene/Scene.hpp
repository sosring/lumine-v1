#pragma once

#include <array>
#include <iterator>
#include <memory>
#include <vector>
#include <glm/glm.hpp>

#include "Light.hpp"
#include "SceneObject.hpp"
#include "Camera.hpp"

struct ModelOption
{
    const char *name;
    const char *path;
};

static const ModelOption models[] = {
    {   "Earth",       "res/models/earth/earth.obj"},
    {"Backpack", "res/models/backpack/backpack.obj"},
    {    "Cube",         "res/models/cube/cube.obj"},
    {    "Moon",         "res/models/moon/moon.obj"},
};

class Scene
{
  public:
    void LoadScene();

    void SetModel(int index);
    int SelectedModel() const { return m_selectedModel; }

    void SetGrid(int rows, int columns);
    int Rows() const { return m_rows; }
    int Columns() const { return m_columns; }

    std::vector<SceneObject> &Objects() { return objects; }
    const std::vector<SceneObject> &Objects() const { return objects; }

    DirectionalLight &GetDirectionalLight() { return m_DirectionalLight; }
    const DirectionalLight &GetDirectionalLight() const { return m_DirectionalLight; }

    PointLight &GetPointLight() { return m_pointLight; }
    const PointLight &GetPointLight() const { return m_pointLight; }

    SpotLight &GetSpotLight() { return m_spotLight; }
    const SpotLight &GetSpotLight() const { return m_spotLight; }

    const std::shared_ptr<Camera> &GetSceneCamera() const { return m_sceneCamera; }

  private:
    std::shared_ptr<Model> GetModel(int index);
    void RebuildGrid();

    std::vector<SceneObject> objects;
    std::shared_ptr<Camera> m_sceneCamera = std::make_shared<Camera>();

    DirectionalLight m_DirectionalLight;
    PointLight m_pointLight;
    SpotLight m_spotLight;

    std::array<std::shared_ptr<Model>, std::size(models)> m_modelCache;
    int m_selectedModel = 2; // Cube
    int m_rows = 2;
    int m_columns = 2;
};
