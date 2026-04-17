#ifndef SCENE_HPP
#define SCENE_HPP

#include <memory>

class Scene {
public:
    virtual ~Scene() = default;

    virtual void Update() = 0;
    virtual void Draw() = 0;

    virtual bool IsFinished() const = 0;
    virtual std::unique_ptr<Scene> GetNextScene() = 0;
};

#endif
