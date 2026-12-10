#include "scene/SceneManager.h"

#include "core/DxInclude.h"
#include "scene/CollectionScene.h"
#include "scene/InGameScene.h"
#include "scene/ResultScene.h"
#include "scene/TitleScene.h"
#include "scene/UiDraw.h"

SceneManager::SceneManager(GameContext& ctx)
    : ctx_(ctx)
    , currentId_(SceneId::None)
    , pending_(SceneId::None)
{
}

void SceneManager::Request(SceneId id)
{
    pending_ = id;
}

void SceneManager::ApplyPending()
{
    if (pending_ == SceneId::None) return;
    const SceneId next = pending_;
    pending_ = SceneId::None;

    if (current_) {
        current_->Exit();
        current_.reset();
    }
    current_ = Create(next);
    currentId_ = current_ ? next : SceneId::None;
    if (current_) {
        AppLogAdd("シーン切り替え：%s\n", UiDraw::ToAnsi(current_->Name()).c_str());
        current_->Enter();
    }
}

void SceneManager::Update(float dt)
{
    if (current_) current_->Update(dt);
}

void SceneManager::Draw()
{
    if (current_) current_->Draw();
}

SceneId SceneManager::CurrentId() const
{
    return currentId_;
}

const wchar_t* SceneManager::CurrentName() const
{
    return current_ ? current_->Name() : L"None";
}

std::unique_ptr<Scene> SceneManager::Create(SceneId id)
{
    switch (id) {
    case SceneId::Title:      return std::make_unique<TitleScene>(ctx_);
    case SceneId::InGame:     return std::make_unique<InGameScene>(ctx_);
    case SceneId::Result:     return std::make_unique<ResultScene>(ctx_);
    case SceneId::Collection: return std::make_unique<CollectionScene>(ctx_);
    default:                  return nullptr;
    }
}
